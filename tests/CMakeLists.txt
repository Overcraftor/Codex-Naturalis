add_executable(Codex_Tests tests.cpp)
target_link_libraries(Codex_Tests PRIVATE CoreLib)

# les tests lisent les cartes dans assets/, comme le jeu
add_custom_command(TARGET Codex_Tests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:Codex_Tests>/assets"
)

add_test(NAME Codex_Tests COMMAND Codex_Tests WORKING_DIRECTORY $<TARGET_FILE_DIR:Codex_Tests>)
