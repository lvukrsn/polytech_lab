cmake_minimum_required(VERSION 3.20)
project(SeaBattleAdvanced LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CORE_SOURCES
    src/core/Types.cpp
    src/core/Cell.cpp
    src/core/Ship.cpp
    src/core/Board.cpp
    src/core/FleetIO.cpp
    src/core/Player.cpp
    src/core/Game.cpp
)

add_library(SeaBattleCore STATIC ${CORE_SOURCES})
target_include_directories(SeaBattleCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(SeaBattleTests tests/CoreTests.cpp)
target_link_libraries(SeaBattleTests PRIVATE SeaBattleCore)

if(WIN32)
    add_executable(SeaBattleServer
        src/server/main.cpp
        src/server/BattleServer.cpp
        src/core/NetUtils.cpp
    )
    target_include_directories(SeaBattleServer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(SeaBattleServer PRIVATE SeaBattleCore ws2_32)

    add_executable(SeaBattleClient
        src/client/main.cpp
        src/client/BattleClient.cpp
        src/core/NetUtils.cpp
    )
    target_include_directories(SeaBattleClient PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(SeaBattleClient PRIVATE SeaBattleCore ws2_32)
endif()

enable_testing()
add_test(NAME CoreTests COMMAND SeaBattleTests)
