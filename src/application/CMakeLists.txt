add_executable(annual_fish_speaker_election main-fishspeaker.cpp
        Scenes.cpp
        Scenes.h
        Constants.h
        Game.cpp
        Game.h
        Helper.cpp
        Helper.h
        Application.cpp
        Application.h
        CoreGameScene.cpp
        CharacterSelectionScene.cpp)
target_link_libraries(annual_fish_speaker_election PRIVATE common raylib_static)
