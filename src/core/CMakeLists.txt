add_library(CoreLib STATIC)
target_sources(CoreLib
        PRIVATE cards/Face.cpp 
                cards/Coin.cpp 
                cards/Carte.cpp 
                scoring/RegleDePoints.cpp 
                scoring/Objectif.cpp 
                scoring/ScoreFinal.cpp 
                board/Manuscrit.cpp 
                engine/Pioche.cpp 
                engine/GameFactory.cpp 
                engine/Partie.cpp
                players/Participant.cpp 
                players/Joueur.cpp 
                players/Tybor.cpp
                Regnes.cpp
        INTERFACE
        FILE_SET HEADERS
        FILES
            cards/Face.h
            cards/Coin.h
            cards/Carte.h
            Types.h
            Regnes.h
            scoring/RegleDePoints.h
            scoring/Objectif.h
            scoring/ScoreFinal.h
            board/Manuscrit.h
            engine/Pioche.h
            engine/GameFactory.h
            engine/Partie.h
            players/Participant.h
            players/Joueur.h
            players/Tybor.h)


include(FetchContent)
FetchContent_Declare(
        json
        URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
        DOWNLOAD_EXTRACT_TIMESTAMP true
)
FetchContent_MakeAvailable(json)

# json reader (PUBLIC car Partie.h inclut json_fwd.hpp)
target_link_libraries(CoreLib PUBLIC nlohmann_json::nlohmann_json)

target_include_directories(CoreLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
