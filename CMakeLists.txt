cmake_minimum_required(VERSION 3.12...3.31)
project(url-shortener CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(DownloadUserver)

find_package(userver COMPONENTS core postgresql QUIET)
if(NOT userver_FOUND)
  set(USERVER_FEATURE_POSTGRESQL ON)
  download_userver(TRY_DIR third_party/userver)
endif()

userver_setup_environment()

userver_embed_file(${PROJECT_NAME}_web NAME shortener_index FILEPATH web/index.html)
userver_embed_file(${PROJECT_NAME}_styles NAME shortener_styles FILEPATH web/styles.css)
userver_embed_file(${PROJECT_NAME}_script NAME shortener_script FILEPATH web/app.js)

include_directories(src)
add_library(${PROJECT_NAME}_objs OBJECT
  src/handlers/home_page.cpp
  src/handlers/home_page.hpp
  src/handlers/shortener.hpp
  src/handlers/shortener.cpp
  src/storage/link_repository.cpp
  src/storage/link_repository.hpp
  src/utils/blacklist.hpp
  src/utils/url.cpp
  src/utils/url.hpp
)
target_link_libraries(${PROJECT_NAME}_objs
  PUBLIC userver::core userver::postgresql
  PRIVATE ${PROJECT_NAME}_web ${PROJECT_NAME}_styles ${PROJECT_NAME}_script
)

add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_objs)

userver_testsuite_add_simple()

include(GNUInstallDirs)

if(DEFINED ENV{PREFIX})
  message(STATUS "Set install prefix: $ENV{PREFIX}")
  file(TO_CMAKE_PATH "$ENV{PREFIX}" PREFIX_PATH)
  set(CMAKE_INSTALL_PREFIX "${PREFIX_PATH}")
endif()

file(GLOB CONFIGS_FILES ${CMAKE_CURRENT_SOURCE_DIR}/configs/*.yaml ${CMAKE_CURRENT_SOURCE_DIR}/configs/*.json)

install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_BINDIR} COMPONENT ${PROJECT_NAME})
install(FILES ${CONFIGS_FILES} DESTINATION ${CMAKE_INSTALL_SYSCONFDIR}/${PROJECT_NAME} COMPONENT ${PROJECT_NAME})
