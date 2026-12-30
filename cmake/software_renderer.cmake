# Packs Mesa's software renderer for Windows. Run with:
#   cmake -DOUTPUT=<zip> -P cmake/software_renderer.cmake
cmake_minimum_required(VERSION 3.18)

set(MESA_VERSION 26.3.3)
set(MESA_HASH 13e1eac06eae95235d9fc539479e76249aae620073db2a9f3724c25a4d92f48c)
set(MESA_URL https://github.com/pal1000/mesa-dist-win/releases/download)

get_filename_component(output ${OUTPUT} ABSOLUTE)
set(folder ${output}.files)
file(DOWNLOAD ${MESA_URL}/${MESA_VERSION}/mesa3d-${MESA_VERSION}-release-msvc.7z
    ${folder}/mesa.7z EXPECTED_HASH SHA256=${MESA_HASH})
file(ARCHIVE_EXTRACT INPUT ${folder}/mesa.7z DESTINATION ${folder}
    PATTERNS x64/opengl32.dll x64/libgallium_wgl.dll)
file(COPY ${CMAKE_CURRENT_LIST_DIR}/../assets/mesa-LICENSE.txt DESTINATION ${folder}/x64)
execute_process(
    COMMAND ${CMAKE_COMMAND} -E tar cf ${output} --format=zip
        opengl32.dll libgallium_wgl.dll mesa-LICENSE.txt
    WORKING_DIRECTORY ${folder}/x64 COMMAND_ERROR_IS_FATAL ANY)
file(REMOVE_RECURSE ${folder})
