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


# Bibliothèque nlohmann/json (un seul fichier d'en-tête, copié dans third_party/ pour compiler sans Internet)
target_include_directories(CoreLib PUBLIC ${CMAKE_SOURCE_DIR}/third_party)

target_include_directories(CoreLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
