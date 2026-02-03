configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/debtr.pc.in
    ${CMAKE_CURRENT_BINARY_DIR}/debtr.pc
    @ONLY
)

install(FILES src/debtr.h DESTINATION include)
install(TARGETS debtr LIBRARY DESTINATION lib)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/debtr.pc" DESTINATION lib/pkgconfig)
