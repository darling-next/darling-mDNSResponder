project(libmdns)

# Port the complete client object-layer source set used by Apple's dnssdutil
# Sources phase (BD9BA74A), not the broader mDNSResponder daemon group.
# No standalone libmdns product/export list is published in this 1310 release.
# Daemon trust/AWDL/config-ingestion and DNS-SD IPC units stay in their original
# targets; no upstream platform feature values are changed here.
set(MDNS_SOURCE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(DYLIB_INSTALL_NAME "/usr/lib/libmdns.dylib")
set(DYLIB_COMPAT_VERSION "1.0.0")
set(DYLIB_CURRENT_VERSION "1310.140.1")

add_darling_library(libmdns
    mdns_address.c
    mdns_dns_service.c
    mdns_helpers.c
    mdns_interface_monitor.c
    mdns_managed_defaults.c
    mdns_message.c
    mdns_object.c
    mdns_objects.m
    mdns_resolver.c
    mdns_set.c
    mdns_symptoms.c
    "${MDNS_SOURCE_ROOT}/Clients/dnssdutil/DNSMessage.c"
    "${MDNS_SOURCE_ROOT}/mDNSMacOSX/HTTPUtilities.m"
    "${MDNS_SOURCE_ROOT}/mDNSMacOSX/DNSHeuristics.m"
)
make_fat(libmdns)
set_target_properties(libmdns PROPERTIES OUTPUT_NAME "mdns")

target_include_directories(libmdns PRIVATE
    "${MDNS_SOURCE_ROOT}/darling"
    "${MDNS_SOURCE_ROOT}/mDNSShared"
    "${MDNS_SOURCE_ROOT}/mDNSCore"
    "${MDNS_SOURCE_ROOT}/mDNSMacOSX"
    "${MDNS_SOURCE_ROOT}/Clients/dnssdutil"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_definitions(libmdns PRIVATE
    PRIVATE=1
    __APPLE_USE_RFC_3542=1
    APPLE_OSX_mDNSResponder=1
    __MigTypeCheck=1
    "mDNSResponderVersion=\"(Engineering Build)\""
    LEGACY_NAT_TRAVERSAL_
    _BUILDING_XCODE_PROJECT_=1
    USE_LIBIDN=1
    USE_SYSTEMCONFIGURATION_PRIVATE_HEADERS
    MDNSRESPONDER_PLATFORM_APPLE=1
    DSO_USES_NETWORK_FRAMEWORK
)
target_compile_options(libmdns PRIVATE -fblocks -fwrapv)

# The Apple project enables ARC, with mdns_objects.m explicitly opting out.
# Keep the allocator unit MRC and the real HTTP/CF-transfer providers ARC.
set_source_files_properties(
    "${MDNS_SOURCE_ROOT}/mDNSMacOSX/HTTPUtilities.m"
    "${MDNS_SOURCE_ROOT}/mDNSMacOSX/DNSHeuristics.m"
    PROPERTIES COMPILE_OPTIONS "-fobjc-arc"
)
set_source_files_properties(mdns_objects.m PROPERTIES COMPILE_OPTIONS "-fno-objc-arc")

target_link_libraries(libmdns PRIVATE
    system
    objc
    CoreFoundation
    Foundation
    CFNetwork
    IOKit
    Security
    SystemConfiguration
    libnetwork
)

install(TARGETS libmdns DESTINATION libexec/darling/usr/lib)
