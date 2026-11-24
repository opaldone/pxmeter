cmake_minimum_required(VERSION 3.19)
project(pxmeter LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
find_package(QT NAMES Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(pxmeter
    main.cpp

	cms/pxopacity/pxopacity.h
	cms/pxrules/pxrules.h
	cms/pxutils/pxdragger.h
	cms/pxwindow/lib/mover.h
	cms/pxwindow/pxwindow.h
	cms/pxinfo/pxinfo.h
	cms/pxrule/pxrule.h
	cms/pxzoomic/pxzoomic.h
	cms/pxsize/pxsize.h
	cms/pxcolorinfo/pxcolorinfo.h
	cms/pxcoloric/pxcoloric.h

	cms/pxopacity/pxopacity.cpp
	cms/pxutils/pxdragger.cpp
	cms/pxwindow/lib/mover.cpp
	cms/pxrules/pxrules.cpp
	cms/pxwindow/pxwindow.cpp
	cms/pxinfo/pxinfo.cpp
	cms/pxrule/pxrule.cpp
	cms/pxzoomic/pxzoomic.cpp
	cms/pxsize/pxsize.cpp
	cms/pxcolorinfo/pxcolorinfo.cpp
	cms/pxcoloric/pxcoloric.cpp
)

target_link_libraries(pxmeter
    PRIVATE
        Qt::Core
)

target_link_libraries(pxmeter PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

install(TARGETS pxmeter
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

set_target_properties(pxmeter PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/../bin"
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wunused-variable -Wunused-parameter)
endif()

