option(BUILD_EMULATOR "Build an emulator instead of picoLCD driver." OFF)

if(BUILD_EMULATOR)
	find_package(Qt4 REQUIRED)
	include(${QT_USE_FILE})

	include_directories(${CMAKE_CURRENT_SOURCE_DIR})

	#qt_wrap_cpp(EmulatorWraps WRAPPED_FILES
	#	emulator/main.h
	#)

	add_library(displaydriver STATIC
		drv_emulator.cpp
		emulator/main.cpp
	#	${WRAPPED_FILES}
	)

	set(LIBRARIES ${QT_LIBRARIES})
else(BUILD_EMULATOR)
	add_library(displaydriver STATIC
		drv_picoLCDGraphic.c
	)

	set(LIBRARIES usb)
endif(BUILD_EMULATOR)

target_link_libraries(displaydriver ${LIBRARIES})
