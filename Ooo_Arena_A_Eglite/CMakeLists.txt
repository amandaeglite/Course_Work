cmake_minimum_required(VERSION 3.16)
project(OOO_Arena)

set(CMAKE_CXX_STANDARD 14)

add_executable(OOO_Arena
    main.cpp
    Hero.cpp
    Hero.h
    QuestSystem.cpp
    QuestSystem.h)