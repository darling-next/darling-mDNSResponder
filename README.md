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

The existing CMake configuration leaves ARC disabled. These portability changes
do not define a standalone `libmdns` product or remove any source from the Apple
implementation. Remaining integration needs correctly typed optional CoreUtils
calls and genuine Network resolver-configuration, trust-check and other provider
contracts. DNSMessage's original unavailable-symbol errors must be preserved;
generated success/NULL-return implementations are not substitutes.

`mdns_xpc` parses a property list, rejects non-dictionary roots, and converts the
dictionary through Darling's implemented CF-to-XPC bridge. Its temporary CF
objects use explicit balanced releases; it does not impose or guess a resolver
configuration schema.

`DNSMessage.h` includes its public MacTypes and DNS-SD declaration dependencies.
Its fixed-field accessors use byte-width and big-endian helpers, including on
unaligned wire buffers; they do not require a CoreUtils runtime formatter.

Address storage uses the actual Darwin IPv4/IPv6 socket structures, including
their length fields. Interface-name lookup failure is checked directly before
copying its result, and numeric scope parsing retains its normal ownership.
The helper header declares its dispatch/logging dependencies explicitly. Socket
nonblocking setup returns the real POSIX error, not a successful stub result;
clock conversion widens the nanosecond multiplication before division.

## Updating Source

When updating the source code, make sure to refer to the [`Updating Sources`](https://docs.darlinghq.org/contributing/updating-sources/index.html#updating-sources) section from the Darling Docs website. Additional details (if any) can be found in [`darling/notes/UPDATE_SOURCE.md`](darling/notes/UPDATE_SOURCE.md).