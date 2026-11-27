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


namespace he
{
    void Init()
    {static char he_context = 0x2B;}


    namespace terminal
    {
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

    namespace io
    {

        void ClearInput()
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } //ClearInput

    }

} // namespace he
extern "C" {



    const char* He_GetVersion(void) {return He_Ver;}
    void He_Init(void) { he::Init();}
    void He_ClearScreen(void) { he::terminal::ClearScreen();}
    void He_Pause(void){he::terminal::Pause();}
    void He_ClearInput(void) { he::io::ClearInput();}



} // extern "C"
