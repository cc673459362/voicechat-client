cmake_minimum_required(VERSION 3.10)

project(VoiceChatClient)

set(CMAKE_CXX_STANDARD 11)

include_directories(include)

file(GLOB SOURCES
    src/*.cpp
)

add_executable(voicechat-client ${SOURCES})