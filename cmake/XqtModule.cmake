# xqt_add_module(<Name> [DEPENDS <xqt module>...])
#
# Builds modules/<Name>/{include,src} into the library xqt::<Name> (target
# xqt<Name>), linked to Qt6::<Name> and to the xqt modules it depends on.
#
# Every module except Core is optional and skipped, with a status message, when
#   - XQT_WITH_<NAME> is OFF,
#   - Qt6::<Name> was not found, or
#   - an xqt module it depends on was skipped.
#
# Built modules are appended to the global property XQT_MODULES.
function(xqt_add_module name)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "DEPENDS")
    string(TOUPPER "${name}" upper)
    set(target xqt${name})

    if(NOT name STREQUAL "Core")
        if(NOT XQT_WITH_${upper})
            message(STATUS "xqt: ${name} off (XQT_WITH_${upper})")
            return()
        endif()
        if(NOT TARGET Qt6::${name})
            message(STATUS "xqt: ${name} skipped, Qt6::${name} not found")
            return()
        endif()
        foreach(dep IN LISTS arg_DEPENDS)
            if(NOT TARGET xqt${dep})
                message(STATUS "xqt: ${name} skipped, needs xqt::${dep}")
                return()
            endif()
        endforeach()
    endif()

    set(dir "${xqt_SOURCE_DIR}/modules/${name}")
    file(GLOB headers CONFIGURE_DEPENDS "${dir}/include/*.h")
    file(GLOB sources CONFIGURE_DEPENDS "${dir}/src/*.cpp")

    if(XQT_BUILD_SHARED)
        add_library(${target} SHARED ${sources} ${headers})
        target_compile_definitions(${target} PRIVATE XQT_${upper}_LIBRARY)
    else()
        add_library(${target} STATIC ${sources} ${headers})
        target_compile_definitions(${target} PUBLIC XQT_STATIC)
    endif()
    add_library(xqt::${name} ALIAS ${target})

    target_include_directories(${target} PUBLIC
        $<BUILD_INTERFACE:${dir}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/xqt${name}>
    )

    set(deps "")
    foreach(dep IN LISTS arg_DEPENDS)
        list(APPEND deps xqt::${dep})
    endforeach()
    target_link_libraries(${target} PUBLIC Qt6::${name} ${deps})

    set_target_properties(${target} PROPERTIES
        AUTOMOC       ON
        OUTPUT_NAME   "xqt${name}"
        DEBUG_POSTFIX "d"
        EXPORT_NAME   "${name}"
        FOLDER        "xqt"
    )

    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8 /W3 /MP)
    endif()

    source_group(TREE "${dir}" FILES ${headers} ${sources})

    if(XQT_INSTALL)
        install(TARGETS ${target} EXPORT xqtTargets
            ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        )
        install(FILES ${headers} DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/xqt${name}")
    endif()

    set_property(GLOBAL APPEND PROPERTY XQT_MODULES ${name})
endfunction()
