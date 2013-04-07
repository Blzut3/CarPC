find_package(Qt4 COMPONENTS QtCore QtDBus QtGui QtSql REQUIRED)
include(${QT_USE_FILE})

include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_BINARY_DIR}/src ${DISPLAYDRIVER_INCLUDE_DIR} ${PostgreSQL_INCLUDE_DIR})

option(DB_SERVER "Server address.")
option(DB_USERNAME "Database username.")
option(DB_PASSWORD "Database password.")
option(DB_DATABASE "Database database.")
if(NOT DB_SERVER OR NOT DB_USERNAME OR NOT DB_PASSWORD OR NOT DB_DATABASE)
	message(SEND_ERROR "Database variables are not set.")
endif(NOT DB_SERVER OR NOT DB_USERNAME OR NOT DB_PASSWORD OR NOT DB_DATABASE)
add_definitions(-DDB_SERVER=${DB_SERVER} -DDB_USERNAME=${DB_USERNAME} -DDB_PASSWORD=${DB_PASSWORD} -DDB_DATABASE=${DB_DATABASE})

qt_wrap_cpp(PlayerWraps WRAPPED_FILES
	cdripper.h
	dbus.h
	lcddisplay.h
	media.h
	mediaplayer.h
	mouse.h
	pulseaudio.h
	uicontroller.h
	dbus/device.h
	interface/menu.h
	interface/playerpage.h
)

qt4_add_dbus_interfaces(INTERFACE_FILES
	dbus/udisks.xml
	dbus/udiskdevice.xml
)

qt4_add_resources(RESOURCE_FILES res/resources.qrc)

add_executable(carplayer
	cdripper.cpp
	database.cpp
	dbus.cpp
	lcddisplay.cpp
	main.cpp
	media.cpp
	mediaplayer.cpp
	mouse.cpp
	pulseaudio.cpp
	uicontroller.cpp
	dbus/device.cpp
	interface/interface.cpp
	interface/menu.cpp
	interface/menumodel.cpp
	interface/playerpage.cpp
	${INTERFACE_FILES}
	${RESOURCE_FILES}
	${WRAPPED_FILES}
)

target_link_libraries(carplayer displaydriver vlc pulse cddb ${QT_LIBRARIES})

set(OUTPUT_DIR ${CMAKE_BINARY_DIR} CACHE PATH "Directory where the executable will be created." )
set_target_properties(carplayer PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR})
