find_package(PostgreSQL)
find_package(Qt4 COMPONENTS QtCore QtGui REQUIRED)
include(${QT_USE_FILE})

include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${DISPLAYDRIVER_INCLUDE_DIR} ${PostgreSQL_INCLUDE_DIR})

qt_wrap_cpp(PlayerWraps WRAPPED_FILES
	lcddisplay.h
	mouse.h
	uicontroller.h
	interface/menu.h
)

qt4_add_resources(RESOURCE_FILES res/resources.qrc)

add_executable(carplayer
	lcddisplay.cpp
	main.cpp
	mouse.cpp
	uicontroller.cpp
	interface/interface.cpp
	interface/menu.cpp
	interface/menumodel.cpp
	${RESOURCE_FILES}
	${WRAPPED_FILES}
)

target_link_libraries(carplayer displaydriver vlc pulse ${PostgreSQL_LIBRARY} ${QT_LIBRARIES})

set(OUTPUT_DIR ${CMAKE_BINARY_DIR} CACHE PATH "Directory where the executable will be created." )
set_target_properties(carplayer PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR})
