/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 */
#ifndef _SERVICERESOLVER_H_
#define _SERVICERESOLVER_H_


// Class BServiceResolver is a wrapper of the DNS-SD API
// function DNSServiceResolve(). Some of their parameters are identical.

// Instead of using a callback function for asynchronous events,
// this wrapper uses the messaging system of Haiku.
// - The BMessage is the message you want BServiceResolver to send out.
// - The BHandler is the target that receives the messages mentioned above.
// Note that these two parameters are used to initialize a BInvoker, so
// the ownership of the BMessage is taken over and it will be deleted for
// you when no longer needed.

// The messages sent out are containing the following fields:
// - The "interface" field (B_UINT32_TYPE)
// - The "name" field (B_STRING_TYPE)
// - The "host" field (B_STRING_TYPE)
// - The "port" field (B_UINT16_TYPE)
// - The "txt" field (B_RAW_TYPE)
// - Other fields you supplied when you passed in the BMessage argument.
// Note 1: There may be more than one item in a field.
// Note 2: You can take a look at DNSServiceResolveReply() in dns_sd.h
//         for what these fields mean.
// Note 3: This "resolving" operation doesn't return IP addresses.
//         Hostnames are returned instead. And some of these hostnames
//         currently can't be resolved by gethostbyname() and similar
//         functions. Use DNSServiceGetAddrInfo() until we get it done.

// Please refer to the comments of the corresponding functions in dns_sd.h
// for more information.

#include <SupportDefs.h>

class BHandler;
class BInvoker;
class BMessage;

class BServiceResolver {
public:
	BServiceResolver(bool localQuery, uint32 interfaceIndex,
		const char* name, const char* type, const char* domain,
		BMessage* message, BHandler* handler);
	virtual ~BServiceResolver();
	
	status_t InitCheck();
	
private:
	status_t	fInitError;
	BInvoker*	fInvoker;
};

#endif	// _SERVICERESOLVER_H_
