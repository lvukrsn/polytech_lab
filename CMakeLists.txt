cmake_minimum_required(VERSION 3.25)

project(PolytechLabs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ------------------------------------------------------------
# Общие вспомогательные функции
# ------------------------------------------------------------

function(ad_is_ignored path result)
    string(REPLACE "\\" "/" normalized "${path}")

    if(normalized MATCHES "/(\\.git|\\.vs|\\.vscode|build|out|x64|x86|CMakeFiles)/")
        set(${result} TRUE PARENT_SCOPE)
    else()
        set(${result} FALSE PARENT_SCOPE)
    endif()
endfunction()

function(ad_has_main source result)
    file(STRINGS "${source}" entry_lines
        REGEX "^[ \t]*(int|auto)[ \t]+(main|wmain|WinMain|wWinMain)[ \t]*\\("
        LIMIT_COUNT 1
    )

    set(found FALSE)

    if(entry_lines)
        set(found TRUE)
    endif()

    set(${result} "${found}" PARENT_SCOPE)
endfunction()

function(ad_set_output_dirs target)
    set_target_properties("${target}" PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${target}"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/${target}"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/${target}"
    )
endfunction()

function(ad_add_header_directories target headers root)
    set(include_dirs "${root}")

    foreach(header IN LISTS headers)
        get_filename_component(header_dir "${header}" DIRECTORY)
        list(APPEND include_dirs "${header_dir}")
    endforeach()

    list(REMOVE_DUPLICATES include_dirs)

    target_include_directories("${target}" PRIVATE ${include_dirs})
endfunction()

function(ad_apply_export_macros target headers)
    foreach(header IN LISTS headers)
        file(READ "${header}" header_text)

        if(header_text MATCHES "__declspec[ \t]*\\([ \t]*dllexport")
            if(header_text MATCHES "#[ \t]*ifdef[ \t]+([A-Za-z_][A-Za-z0-9_]*)")
                target_compile_definitions(
                    "${target}" PRIVATE "${CMAKE_MATCH_1}"
                )
            endif()
        endif()
    endforeach()
endfunction()

# Копирование ресурсов рядом с EXE.
function(ad_copy_assets target root)
    file(GLOB_RECURSE assets
        LIST_DIRECTORIES false
        CONFIGURE_DEPENDS
        "${root}/*.dat"
        "${root}/*.txt"
        "${root}/*.csv"
        "${root}/*.bin"
        "${root}/*.json"
        "${root}/*.xml"
        "${root}/*.ini"
        "${root}/*.dll"
    )

    foreach(asset IN LISTS assets)
        ad_is_ignored("${asset}" ignored)

        if(ignored)
            continue()
        endif()

        get_filename_component(filename "${asset}" NAME)

        if(asset MATCHES "\\.dll$")
            set(destination_dir "$<TARGET_FILE_DIR:${target}>")
            set(destination "${destination_dir}/${filename}")
        else()
            file(RELATIVE_PATH relative_path "${root}" "${asset}")
            get_filename_component(relative_dir "${relative_path}" DIRECTORY)

            if(relative_dir STREQUAL ".")
                set(destination_dir "$<TARGET_FILE_DIR:${target}>")
            else()
                set(destination_dir "$<TARGET_FILE_DIR:${target}>/${relative_dir}")
            endif()

            set(destination "${destination_dir}/${filename}")
        endif()

        add_custom_command(TARGET "${target}" POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E make_directory
                "${destination_dir}"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${asset}" "${destination}"
            VERBATIM
        )
    endforeach()
endfunction()

# ------------------------------------------------------------
# Автоматическое обнаружение библиотек и EXE
# ------------------------------------------------------------

set_property(GLOBAL PROPERTY AD_EXE_TARGETS "")
set_property(GLOBAL PROPERTY AD_DLL_TARGETS "")
set_property(GLOBAL PROPERTY AD_PREBUILT_DLLS "")

# Ищем все папки lab1, lab2, lab11, lab12 и т. д.
file(GLOB lab_directories
    LIST_DIRECTORIES true
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/lab*"
)

foreach(lab_dir IN LISTS lab_directories)

    if(NOT IS_DIRECTORY "${lab_dir}")
        continue()
    endif()

    get_filename_component(lab_name "${lab_dir}" NAME)

    if(NOT lab_name MATCHES "^lab[0-9]+")
        continue()
    endif()

    # Если внутри уже есть отдельный CMake-проект,
    # не вмешиваемся в его работу.
    if(EXISTS "${lab_dir}/CMakeLists.txt")
        message(STATUS "Skipping independent project: ${lab_name}")
        continue()
    endif()

    message(STATUS "Scanning project: ${lab_name}")

    # Ищем исходники.
    file(GLOB_RECURSE all_cpp
        LIST_DIRECTORIES false
        CONFIGURE_DEPENDS
        "${lab_dir}/*.cpp"
        "${lab_dir}/*.cxx"
        "${lab_dir}/*.cc"
    )

    # Ищем заголовочные файлы.
    file(GLOB_RECURSE all_headers
        LIST_DIRECTORIES false
        CONFIGURE_DEPENDS
        "${lab_dir}/*.h"
        "${lab_dir}/*.hpp"
        "${lab_dir}/*.hh"
    )

    set(app_sources "")
    set(main_sources "")
    set(dll_sources "")
    set(static_sources "")

    # Разделяем исходники по назначению.
    foreach(source IN LISTS all_cpp)

        ad_is_ignored("${source}" ignored)

        if(ignored)
            continue()
        endif()

        file(RELATIVE_PATH relative_source "${lab_dir}" "${source}")
        string(REPLACE "\\" "/" relative_source "${relative_source}")

        if(relative_source MATCHES "(^|/)(dll|shared|plugins)(/|$)")
            list(APPEND dll_sources "${source}")
            continue()
        endif()

        if(relative_source MATCHES "(^|/)(lib|libs|static)(/|$)")
            list(APPEND static_sources "${source}")
            continue()
        endif()

        list(APPEND app_sources "${source}")

        ad_has_main("${source}" has_main)

        if(has_main)
            list(APPEND main_sources "${source}")
        endif()
    endforeach()

    # Фильтруем заголовки.
    set(valid_headers "")

    foreach(header IN LISTS all_headers)
        ad_is_ignored("${header}" ignored)

        if(NOT ignored)
            list(APPEND valid_headers "${header}")
        endif()
    endforeach()

    # Определяем DLL, которая лежит прямо в корне папки.
    # Признаки: DllMain или экспортируемые функции.
    set(root_dll FALSE)

    if(NOT main_sources AND NOT dll_sources AND app_sources)
        foreach(source IN LISTS app_sources)
            file(READ "${source}" source_text)

            if(source_text MATCHES "DllMain")
                set(root_dll TRUE)
            endif()
        endforeach()

        foreach(header IN LISTS valid_headers)
            file(READ "${header}" header_text)

            if(header_text MATCHES "__declspec[ \t]*\\([ \t]*dllexport")
                set(root_dll TRUE)
            endif()
        endforeach()

        if(root_dll)
            set(dll_sources "${app_sources}")
            set(app_sources "")
        endif()
    endif()

    # --------------------------------------------------------
    # Создание DLL
    # --------------------------------------------------------

    set(dll_target "")

    if(dll_sources)

        if(root_dll)
            set(dll_target "${lab_name}")
        else()
            set(dll_target "${lab_name}_dll")
        endif()

        string(MAKE_C_IDENTIFIER "${dll_target}" dll_target)

        add_library("${dll_target}" SHARED ${dll_sources})

        set_target_properties("${dll_target}" PROPERTIES
            OUTPUT_NAME "${lab_name}"
        )

        ad_set_output_dirs("${dll_target}")
        ad_add_header_directories("${dll_target}" "${valid_headers}" "${lab_dir}")
        ad_apply_export_macros("${dll_target}" "${valid_headers}")

        set_property(GLOBAL APPEND PROPERTY
            AD_DLL_TARGETS "${dll_target}"
        )

        message(STATUS "  DLL target: ${dll_target}")
    endif()

    # --------------------------------------------------------
    # Создание статической LIB
    # --------------------------------------------------------

    set(static_target "")

    if(static_sources)

        set(static_target "${lab_name}_static")
        string(MAKE_C_IDENTIFIER "${static_target}" static_target)

        add_library("${static_target}" STATIC ${static_sources})

        set_target_properties("${static_target}" PROPERTIES
            OUTPUT_NAME "${lab_name}"
        )

        ad_set_output_dirs("${static_target}")
        ad_add_header_directories("${static_target}" "${valid_headers}" "${lab_dir}")

        message(STATUS "  STATIC target: ${static_target}")
    endif()

    # --------------------------------------------------------
    # Создание EXE по найденным main()
    # --------------------------------------------------------

    list(LENGTH main_sources main_count)

    set(lab_executables "")

    set(entry_index 0)

    foreach(entry IN LISTS main_sources)

        math(EXPR entry_index "${entry_index} + 1")

        get_filename_component(entry_dir "${entry}" DIRECTORY)
        get_filename_component(entry_name "${entry}" NAME_WE)

        # Если точка входа одна — подключаем все исходники.
        # Если несколько — подключаем вспомогательные
        # файлы из той же папки, исключая остальные main().
        if(main_count EQUAL 1)
            set(target_sources ${app_sources})
        else()
            set(target_sources "")

            foreach(source IN LISTS app_sources)
                get_filename_component(source_dir "${source}" DIRECTORY)

                if(source_dir STREQUAL entry_dir)
                    list(FIND main_sources "${source}" source_is_entry)

                    if(source_is_entry EQUAL -1)
                        list(APPEND target_sources "${source}")
                    endif()
                endif()
            endforeach()
        endif()

        list(APPEND target_sources "${entry}")
        list(REMOVE_DUPLICATES target_sources)

        if(main_count EQUAL 1)
            set(target_name "${lab_name}")
        else()
            set(target_name "${lab_name}_${entry_name}")
        endif()

        string(MAKE_C_IDENTIFIER "${target_name}" target_name)

        # Защита от одинаковых имён EXE.
        if(TARGET "${target_name}")
            set(target_name "${target_name}_${entry_index}")
        endif()

        add_executable("${target_name}" ${target_sources})

        set_target_properties("${target_name}" PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${lab_name}"
            OUTPUT_NAME "${entry_name}"
        )

        ad_add_header_directories("${target_name}" "${valid_headers}" "${lab_dir}")

        # Подключаем локальные библиотеки проекта.
        if(dll_target)
            target_link_libraries("${target_name}" PRIVATE "${dll_target}")
        endif()

        if(static_target)
            target_link_libraries("${target_name}" PRIVATE "${static_target}")
        endif()

        # Поддержка стандартных MSVC-зависимостей,
        # объявленных через #pragma comment(lib, "...").
        foreach(source IN LISTS target_sources)

            file(STRINGS "${source}" pragma_lines
                REGEX "#[ \t]*pragma[ \t]+comment"
            )

            foreach(pragma_line IN LISTS pragma_lines)

                if(pragma_line MATCHES "lib[ \t]*,[ \t]*\"([^\"]+\\.lib)\"")
                    set(library_file "${CMAKE_MATCH_1}")
                    get_filename_component(library_name "${library_file}" NAME_WE)

                    file(GLOB matching_libs
                        LIST_DIRECTORIES false
                        "${lab_dir}/${library_file}"
                        "${lab_dir}/lib/${library_file}"
                        "${lab_dir}/*/${library_file}"
                    )

                    if(matching_libs)
                        target_link_libraries("${target_name}" PRIVATE ${matching_libs})
                    else()
                        target_link_libraries("${target_name}" PRIVATE "${library_name}")
                    endif()
                endif()
            endforeach()
        endforeach()

        # Сохраняем информацию для последующей настройки DLL.
        set_property(TARGET "${target_name}" PROPERTY
            AD_SOURCE_FILES "${target_sources}"
        )

        set_property(GLOBAL APPEND PROPERTY
            AD_EXE_TARGETS "${target_name}"
        )

        list(APPEND lab_executables "${target_name}")

        ad_copy_assets("${target_name}" "${lab_dir}")

        message(STATUS "  EXE target: ${target_name}")
    endforeach()

    # Если есть DLL в подпапке и EXE в этой же лабораторной,
    # копируем библиотеку рядом с EXE после сборки.
    if(dll_target)
        foreach(target_name IN LISTS lab_executables)

            add_dependencies("${target_name}" "${dll_target}")

            add_custom_command(TARGET "${target_name}" POST_BUILD
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                    "$<TARGET_FILE:${dll_target}>"
                    "$<TARGET_FILE_DIR:${target_name}>"
                VERBATIM
            )
        endforeach()
    endif()

    # Сохраняем готовые DLL для поиска зависимостей между папками.
    file(GLOB_RECURSE local_dlls
        LIST_DIRECTORIES false
        CONFIGURE_DEPENDS
        "${lab_dir}/*.dll"
    )

    foreach(dll_file IN LISTS local_dlls)
        ad_is_ignored("${dll_file}" ignored)

        if(NOT ignored)
            set_property(GLOBAL APPEND PROPERTY
                AD_PREBUILT_DLLS "${dll_file}"
            )
        endif()
    endforeach()

    if(NOT main_sources AND NOT dll_sources AND NOT static_sources)
        message(WARNING "No executable or library detected in ${lab_name}")
    endif()

endforeach()

# ------------------------------------------------------------
# Связываем EXE с DLL из соседних папок.
# Пример: LoadLibraryW(L"lab8.dll")
# ------------------------------------------------------------

get_property(all_exes GLOBAL PROPERTY AD_EXE_TARGETS)
get_property(all_dlls GLOBAL PROPERTY AD_DLL_TARGETS)
get_property(all_prebuilt_dlls GLOBAL PROPERTY AD_PREBUILT_DLLS)

foreach(exe_target IN LISTS all_exes)

    get_target_property(exe_sources "${exe_target}" AD_SOURCE_FILES)

    foreach(source IN LISTS exe_sources)

        file(READ "${source}" source_text)

        string(REGEX MATCHALL
            "LoadLibrary[A-Za-z0-9_]*[ \t]*\\([ \t]*L?\"[^\"]+\\.dll\""
            load_calls
            "${source_text}"
        )

        foreach(load_call IN LISTS load_calls)

            if(load_call MATCHES "L?\"([^\"]+\\.dll)\"")

                get_filename_component(requested_dll "${CMAKE_MATCH_1}" NAME)
                get_filename_component(requested_name "${requested_dll}" NAME_WE)

                set(found_dll FALSE)

                foreach(dll_target IN LISTS all_dlls)

                    get_target_property(dll_output "${dll_target}" OUTPUT_NAME)

                    if(dll_output STREQUAL requested_name)

                        add_dependencies("${exe_target}" "${dll_target}")

                        add_custom_command(TARGET "${exe_target}" POST_BUILD
                            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                                "$<TARGET_FILE:${dll_target}>"
                                "$<TARGET_FILE_DIR:${exe_target}>"
                            VERBATIM
                        )

                        set(found_dll TRUE)

                        message(STATUS
                            "  ${exe_target} uses generated DLL: ${dll_target}"
                        )

                        break()
                    endif()
                endforeach()

                # Если DLL уже собрана отдельно, ищем её среди файлов репозитория.
                if(NOT found_dll)

                    foreach(prebuilt_dll IN LISTS all_prebuilt_dlls)
                        get_filename_component(prebuilt_name "${prebuilt_dll}" NAME)

                        if(prebuilt_name STREQUAL requested_dll)

                            add_custom_command(TARGET "${exe_target}" POST_BUILD
                                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                                    "${prebuilt_dll}"
                                    "$<TARGET_FILE_DIR:${exe_target}>"
                                VERBATIM
                            )

                            message(STATUS
                                "  ${exe_target} uses external DLL: ${requested_dll}"
                            )

                            break()
                        endif()
                    endforeach()
                endif()
            endif()
        endforeach()
    endforeach()
endforeach()

# ------------------------------------------------------------
# Итог сканирования
# ------------------------------------------------------------

get_property(all_exes GLOBAL PROPERTY AD_EXE_TARGETS)
get_property(all_dlls GLOBAL PROPERTY AD_DLL_TARGETS)

list(LENGTH all_exes exe_count)
list(LENGTH all_dlls dll_count)
message(STATUS "========================================")
message(STATUS "Auto-discovery completed")
message(STATUS "Executable targets: ${exe_count}")
message(STATUS "DLL targets: ${dll_count}")
message(STATUS "========================================")
