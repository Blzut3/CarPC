find_package(PostgreSQL)
find_package(Qt4 COMPONENTS QtCore REQUIRED)
include(${QT_USE_FILE})

include_directories(${DISPLAYDRIVER_INCLUDE_DIR} ${PostgreSQL_INCLUDE_DIR})

qt_wrap_cpp(PlayerWraps WRAPPED_FILES
	display.h
)

add_executable(carplayer
	display.cpp
	main.cpp
	${WRAPPED_FILES}
)

target_link_libraries(carplayer displaydriver vlc pulse ${PostgreSQL_LIBRARY} ${QT_LIBRARIES})

set(OUTPUT_DIR ${CMAKE_BINARY_DIR} CACHE PATH "Directory where the executable will be created." )
set_target_properties(carplayer PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR})
