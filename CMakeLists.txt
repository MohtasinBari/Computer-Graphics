cmake_minimum_required(VERSION 3.20)
project(CGProject CXX)
set(CMAKE_CXX_STANDARD 17)

set(FREEGLUT_DIR "C:/freeglut")

add_executable(CGProject GLUT.cpp)
target_include_directories(CGProject PRIVATE "${FREEGLUT_DIR}/include")
target_link_libraries(CGProject PRIVATE
        "${FREEGLUT_DIR}/lib/x64/libfreeglut.a"
        opengl32 glu32)

add_custom_command(TARGET CGProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FREEGLUT_DIR}/bin/x64/freeglut.dll"
        $<TARGET_FILE_DIR:CGProject>)