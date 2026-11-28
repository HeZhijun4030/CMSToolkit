/*
 * Copyright (c) 2026 HeZhijun (CodeManStudio)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 */

/**
 * @file   he_toolkit_dll.cpp
 * @brief  He Cross-platform C++ utility toolkit dll source
 * @author HeZhijun4030
 * @date   2026-05-28
 */
#include "he_toolkit_dll.hpp"


namespace hzj
{
    namespace constant
    {
        void Init()
        {constexpr static char he_context = 0x2B;}
        const char spdlog_pattern[]="[%H:%M:%S][%^%l%$][%n]: %v";


    }


    namespace terminal
    {

        namespace io
        {

            void ClearInput()
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            } //ClearInput

            std::string SafeInput(const std::string_view Prompt)
            {
                std::string Result;
                while (true) {
                    std::cout << Prompt;
                    if (!std::getline(std::cin, Result)) {
                        if (std::cin.eof())
                            throw std::runtime_error("Input stream closed unexpectedly");
                        ClearInput();
                        std::cout << "Input error, please try again\n";
                        continue;
                    }
                    return Result;
                }

            }

        }


        void ClearScreen()
        {
#if defined(_WIN32) || defined(_WIN64)
            system("cls");
#else
            system("clear");
#endif
        }
        void Pause()
        {if (std::cin.rdbuf()->in_avail() > 0) {std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');} else {std::cin.get();}}
    }



} // namespace he
extern "C" {



    const char* He_GetVersion(void) {return He_Ver;}
    void He_Init(void) { hzj::constant::Init();}
    void He_ClearScreen(void) { hzj::terminal::ClearScreen();}
    void He_Pause(void){hzj::terminal::Pause();}
    const char* He_SafeInput(const char promt[]) {
        thread_local std::string sBuf;
        try {
            sBuf = hzj::terminal::io::SafeInput(promt);
        } catch (...) {
            sBuf.clear();
        }
        return sBuf.c_str();
    }
    void He_ClearInput(void) { hzj::terminal::io::ClearInput();}



} // extern "C"
