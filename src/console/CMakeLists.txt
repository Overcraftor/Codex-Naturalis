add_executable(Codex_Console)
target_sources(Codex_Console
        PRIVATE main.cpp Console.cpp Affichage.cpp)
target_link_libraries(Codex_Console PRIVATE CoreLib)

add_custom_command(TARGET Codex_Console POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:Codex_Console>/assets"
)
