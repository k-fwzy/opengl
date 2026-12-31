#pragma once

#include <iostream>
#include <sstream>
#include <fstream>
#include "core_types.hpp"

using namespace core;

const Result<str>
get_file_content(
    const str& file_name
){
    if(file_name.empty())
        return Err::crit("file not provided );");

    std::ifstream in(file_name.c_str(),
                            std::ios
                               ::binary);
    if(!in)
        return Err::crit("couldn't open file <{}>", 
                                        file_name);

    in.seekg(0, std::ios
                   ::end);

    const auto size = in.tellg();
    if(size < 0)
        return Err::crit("couldn't size file <{}>", 
                                            file_name);

    str contents(static_cast<usize>(size),
                                    '\0');

    in.seekg(0, std::ios
                   ::beg);
    if(!in.read(contents.data(),
                static_cast<isize>(size)))
        return Err::crit("failed to read file <{}>", 
                                            file_name);
    return contents;
}