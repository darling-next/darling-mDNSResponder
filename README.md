# darling-mDNSResponder

## Upstream URL

https://github.com/apple-oss-distributions/mDNSResponder/tree/mDNSResponder-1310.140.1

## Object-layer integration

The `mdns_objects` implementation uses libdispatch's real `OS_object` classes,
allocation and reference counting. Its CF collection callbacks retain these
objects, and final release runs the kind finalizers from child to parent.
The Objective-C descriptions consume a retained CF string and return it with
normal method ownership; the non-ARC build autoreleases that string.
Nullable C-string cleanup uses standard `free`, including `free(NULL)`.

The standalone Darling `libmdns` CMake target packages the complete 14-source
client object-layer set from Apple's `dnssdutil` Sources phase (`BD9BA74A`):
11 object-layer units plus the real DNSMessage, HTTPUtilities and DNSHeuristics
providers. This release publishes no standalone Apple libmdns product or export
list. The newer public 2881.120.11 tree omits the object layer altogether;
updating that source alone does not supply this implementation.

Daemon-only AWDL telemetry, trust-policy and configuration-ingestion units are
not client-library members. DNS-SD IPC/TLV and the log formatter belong to other
Apple targets. Their original sources, headers and platform feature values are
unchanged by this packaging; in particular, `mdns_trust.h` remains in the header
closure. Host macOS library membership is not an iOS trust-policy override.
`mdns_objects.m` stays non-ARC; HTTPUtilities and DNSHeuristics use per-source
ARC so their retained/transfer bridges keep the real ownership contract.

Private HTTP declarations preserve the genuine consumer ABI, not implementations
of missing NSURLSession selectors. Existing unsupported Network/HTTP APIs remain
limitations when executed; library loading and pure wire operations do not prove
TLS, DNS transport, authenticated audit-token identity or every private API.
DNSMessage's original unavailable-symbol errors must be preserved; generated
success/NULL-return implementations are not substitutes.

The separate daemon utility `mdns_xpc` parses a property list, rejects
non-dictionary roots, and converts the dictionary through Darling's implemented
CF-to-XPC bridge. Its temporary CF objects use explicit balanced releases; it
does not impose or guess a resolver configuration schema.

`DNSMessage.h` includes its public MacTypes and DNS-SD declaration dependencies.
Its fixed-field accessors use byte-width and big-endian helpers, including on
unaligned wire buffers; they do not require a CoreUtils runtime formatter.

Address storage uses the actual Darwin IPv4/IPv6 socket structures, including
their length fields. Interface-name lookup failure is checked directly before
copying its result, and numeric scope parsing retains its normal ownership.
The helper header declares its dispatch/logging dependencies explicitly. Socket
nonblocking setup returns the real POSIX error, not a successful stub result;
clock conversion widens the nanosecond multiplication before division.

CoreUtils compatibility declarations preserve the measured x86_64 DataBuffer
layout and typed optional calls, not a formatter implementation. The checked
vendored, newer Apple and sibling references did not establish a reusable
genuine CoreUtils DataBuffer provider. The upstream dlopen/dlsym error path
therefore remains authoritative; generated fake-success definitions for its
optional functions are removed rather than deployed. The full DNSMessage
translation unit includes the real dlfcn declarations.

Header helpers implement their actual wire/POSIX consumer contracts: socket
descriptor zero is valid and invalidation closes then resets to -1; failed
`socket`/`if_indextoname` calls preserve errno directly rather than guessing a
private error mapper. The public weak-import spelling aliases WTF's existing
genuine weak-import macro, so absent optional symbols remain absent.

## Updating Source

When updating the source code, make sure to refer to the [`Updating Sources`](https://docs.darlinghq.org/contributing/updating-sources/index.html#updating-sources) section from the Darling Docs website. Additional details (if any) can be found in [`darling/notes/UPDATE_SOURCE.md`](darling/notes/UPDATE_SOURCE.md).