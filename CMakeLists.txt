cmake_minimum_required(VERSION 4.4)
project(RPG)

set(CMAKE_CXX_STANDARD 20)

add_executable(RPG main.cpp
        include/Utils.h
        include/Item.h
        include/Character.h
        include/Player.h
        include/Enemy.h
        src/Item.cpp
        src/Character.cpp
        src/Utils.cpp
        src/Player.cpp
        src/Enemy.cpp
        include/Game.h
        src/Game.cpp
        include/Demon.h
        src/Demon.cpp
        include/TurnResult.h
        include/AttackResult.h
        include/EnemyData.h
        include/DataLoader.h
        src/DataLoader.cpp
        include/ItemData.h)

file(COPY data DESTINATION ${CMAKE_BINARY_DIR})