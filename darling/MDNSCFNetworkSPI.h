/* SPDX-License-Identifier: Apache-2.0
 * Private declarations for this consumer, not runtime implementations.
 * +_disableAppSSO also appears in vendored Apple WebCore PAL.
 * Original-system x86_64 macOS 26.6.2 metadata confirms both void class
 * methods, the BOOL TCP permission and retained OS_nw_activity property.
 * This is not historical 1310 parity or evidence of Darling support:
 * sending an unimplemented selector to a nonnil object remains an error.
 */
#ifndef DARLING_MDNS_CFNETWORK_SPI_H
#define DARLING_MDNS_CFNETWORK_SPI_H

#import <Foundation/Foundation.h>
#include <nw/activity.h>

@interface NSURLSession (MDNSCFNetworkSPI)
+ (void)_disableAppSSO;
+ (void)_disableATS;
@end

@interface NSURLSessionConfiguration (MDNSCFNetworkSPI)
@property BOOL _allowsTCPFastOpen;
@property BOOL _allowsTLSSessionTickets;
@end

@interface NSURLSessionTask (MDNSCFNetworkSPI)
@property (retain) nw_activity_t _nw_activity;
@end

#endif
