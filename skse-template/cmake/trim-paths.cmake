# Keep __FILE__ and std::source_location relative in the plugin and its libraries.
foreach(prefix IN ITEMS "${CMAKE_SOURCE_DIR}" "${CMAKE_BINARY_DIR}" "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include")
    file(TO_NATIVE_PATH "${prefix}" native_prefix)
    add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:/d1trimfile:${native_prefix}>")
endforeach()
