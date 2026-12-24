cmake_minimum_required(VERSION 3.21)
project(vmar_lss_sdk VERSION 0.2.1 LANGUAGES C)
include(GNUInstallDirs)
set(LSS_H15_ROOT "" CACHE PATH "H20 validated staging directory")
set(LSS_H17_PREFIX "" CACHE PATH "Installed pinned vMAR providers")
if(NOT EXISTS "${LSS_H15_ROOT}/C_PASS.txt" OR NOT EXISTS "${LSS_H17_PREFIX}/lib")
 message(FATAL_ERROR "Set LSS_H15_ROOT and LSS_H17_PREFIX from a successful H20 run")
endif()
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_BUILD_WITH_INSTALL_RPATH ON)
if(APPLE)
 set(CMAKE_INSTALL_RPATH "@loader_path")
 set(CMAKE_MACOSX_RPATH ON)
elseif(UNIX)
 set(CMAKE_INSTALL_RPATH "\$ORIGIN")
endif()
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../validation/h20" h20 EXCLUDE_FROM_ALL)
set(libraries vmar_lss vmar_lss_es vmar_lss_lexico vmar_lss_pln vmar_lss_udtmt
 vmar_lss_adtr_textual vmar_lss_expansion vmar_lss_observatorio
 vmar_lss_multilingue vmar_lss_en vmar_lss_mlng_native_es
 vmar_lss_obs_integrado lss_h18_metrics lss_h20_validacion vmar_adtr_shared)
add_custom_target(lss_sdk ALL DEPENDS ${libraries})
install(TARGETS ${libraries} LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
 ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
foreach(repo vMAR.LSS vMAR.LSS.ES vMAR.LSS.Lexico vMAR.LSS.PLN vMAR.LSS.UDTMT
 vMAR.LSS.ADTR.Textual vMAR.LSS.Expansion vMAR.LSS.ObservatorioSemantico
 vMAR.LSS.Multilingue vMAR.LSS.EN vMAR.LSS.Validacion vMAR.ADTR)
 install(DIRECTORY "${LSS_H15_ROOT}/${repo}/include/" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
endforeach()
install(DIRECTORY "${LSS_H15_ROOT}/vMAR.LSS.ES/resources/es" DESTINATION share/vmar_lss/resources)
install(DIRECTORY "${LSS_H15_ROOT}/vMAR.LSS/schemas" DESTINATION share/vmar_lss)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/../cmake/vMAR_LSSConfig.cmake"
 DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vMAR_LSS)
