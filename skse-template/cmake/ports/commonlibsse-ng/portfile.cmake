# alandtse/CommonLibSSE-NG v12.1.0
vcpkg_from_github(
    OUT_SOURCE_PATH source
    REPO alandtse/CommonLibSSE-NG
    REF 8ffc2b74af015f837de53cc02b0cb470a15678e4
    SHA512 a9024e40778c74ec025647132b59a27a35f5229a1fb6c69caad139b342f0a35588d6fee371e7f9212d84916b7ed98f65eacc595e3f94cc230cb9575834465f77
    PATCHES install-config.patch
)

# CommonLib uses MinHook's instruction decoder for patch safety checks.
vcpkg_from_github(
    OUT_SOURCE_PATH minhook
    REPO TsudaKageyu/minhook
    REF v1.3.4
    SHA512 8a33233598b56ad9da44d22d470c2432f68364dac31bc719fcd6b085e681fa10ddd41865fbde056ee7f4e7a075cc135344b6bf444eadbd7e7314ee1bedfd89b5
)

vcpkg_cmake_configure(
    SOURCE_PATH "${source}"
    OPTIONS
        -DBUILD_TESTS=OFF
        -DENABLE_SKYRIM_VR=OFF
        -DSKSE_SUPPORT_XBYAK=ON
        "-DFETCHCONTENT_SOURCE_DIR_HDE64=${minhook}"
)
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(PACKAGE_NAME CommonLibSSE CONFIG_PATH lib/cmake/CommonLibSSE)

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
vcpkg_install_copyright(FILE_LIST
    "${source}/COPYING.txt"
    "${source}/EXCEPTIONS.md"
    "${source}/licenses/LICENSE-MIT.txt"
    "${source}/licenses/LICENSE-hde64.txt"
    "${minhook}/LICENSE.txt"
)
