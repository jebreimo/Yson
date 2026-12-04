//****************************************************************************
// Copyright © 2026 Jan Erik Breimo. All rights reserved.
// Created by Jan Erik Breimo on 2026-12-04.
//
// This file is distributed under the Zero-Clause BSD License.
// License text is included with the source distribution.
//****************************************************************************
#include <iostream>
#include <memory>
#include <Yson/JsonReader.hpp>
#include <Yson/JsonWriter.hpp>

namespace
{
    void copyValue(Yson::JsonReader& reader, Yson::JsonWriter& writer) // NOLINT(*-no-recursion)
    {
        switch (reader.valueType())
        {
        case Yson::ValueType::OBJECT:
            reader.enter();
            writer.beginObject();
            while (reader.nextKey())
            {
                writer.key(Yson::read<std::string>(reader));
                reader.nextValue();
                copyValue(reader, writer);
            }
            writer.endObject();
            reader.leave();
            break;
        case Yson::ValueType::ARRAY:
            reader.enter();
            writer.beginArray();
            while (reader.nextValue())
                copyValue(reader, writer);
            writer.endArray();
            reader.leave();
            break;
        default:
            if (std::string value; reader.readRaw(value))
                writer.rawValue(value);
            else
                throw Yson::YsonReaderException(
                    "Unable to read value.", YSON_DEBUG_LOCATION(),
                    reader.fileName(), reader.lineNumber(),
                    reader.columnNumber());
            break;
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2 || argc > 3)
    {
        std::cerr << "usage: " << argv[0] << " <input file> [<output file>]\n";
        return 1;
    }

    try
    {
        Yson::JsonReader reader(argv[1]);
        std::unique_ptr<Yson::JsonWriter> writer;
        if (argc == 3)
            writer = std::make_unique<Yson::JsonWriter>(argv[2]);
        else
            writer = std::make_unique<Yson::JsonWriter>(std::cout);

        if (reader.nextValue())
        {
            copyValue(reader, *writer);
            writer->rawText("\n");
        }
        writer->flush();
    }
    catch (std::exception& ex)
    {
        std::cerr << ex.what() << "\n";
        return 1;
    }
    return 0;
}
