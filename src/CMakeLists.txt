find_package(Qt4 COMPONENTS QtCore QtGui QtSql REQUIRED)
include(${QT_USE_FILE})

include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${DISPLAYDRIVER_INCLUDE_DIR} ${PostgreSQL_INCLUDE_DIR})

option(DB_SERVER "Server address.")
option(DB_USERNAME "Database username.")
option(DB_PASSWORD "Database password.")
option(DB_DATABASE "Database database.")
if(NOT DB_SERVER OR NOT DB_USERNAME OR NOT DB_PASSWORD OR NOT DB_DATABASE)
	message(SEND_ERROR "Database variables are not set.")
endif(NOT DB_SERVER OR NOT DB_USERNAME OR NOT DB_PASSWORD OR NOT DB_DATABASE)
add_definitions(-DDB_SERVER=${DB_SERVER} -DDB_USERNAME=${DB_USERNAME} -DDB_PASSWORD=${DB_PASSWORD} -DDB_DATABASE=${DB_DATABASE})

qt_wrap_cpp(PlayerWraps WRAPPED_FILES
	lcddisplay.h
	mouse.h
	uicontroller.h
	interface/menu.h
)

qt4_add_resources(RESOURCE_FILES res/resources.qrc)

add_executable(carplayer
	database.cpp
	lcddisplay.cpp
	main.cpp
	mediaplayer.cpp
	mouse.cpp
	uicontroller.cpp
	interface/interface.cpp
	interface/menu.cpp
	interface/menumodel.cpp
	${RESOURCE_FILES}
	${WRAPPED_FILES}
)

target_link_libraries(carplayer displaydriver vlc pulse ${QT_LIBRARIES})

set(OUTPUT_DIR ${CMAKE_BINARY_DIR} CACHE PATH "Directory where the executable will be created." )
set_target_properties(carplayer PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR})
