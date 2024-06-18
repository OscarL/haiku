/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 */
#ifndef _ENUMERATEDOMAINS_H_
#define _ENUMERATEDOMAINS_H_


// Class BEnumerateDomains is a wrapper of the DNS-SD API
// function DNSServiceEnumerateDomains(). Some of their 
// parameters are identical.

// Instead of using a callback function for asynchronous events,
// this wrapper uses the messaging system of Haiku.
// - The BMessage is the message you want BEnumerateDomains to send out.
// - The BHandler is the target that receives the messages mentioned above.
// Note that these two parameters are used to initialize a BInvoker, so
// the ownership of the BMessage is taken over and it will be deleted for
// you when no longer needed.

// The messages sent out are containing the following fields:
// - The "add" field (B_BOOL_TYPE)
// - The "default" field (B_BOOL_TYPE)
// - The "interface" field (B_UINT32_TYPE)
// - The "domain" field (B_STRING_TYPE)
// - Other fields you supplied when you passed in the BMessage argument.
// Note 1: There may be more than one item in a field.
// Note 2: You can take a look at DNSServiceDomainEnumReply() in dns_sd.h
// for what these fields mean.

// Please refer to the comments of the corresponding functions in dns_sd.h
// for more information.

#include <SupportDefs.h>

class BHandler;
class BInvoker;
class BMessage;

enum enum_type {
	B_BROWSE_DOMAINS = 0x40,
	B_REGISTRATION_DOMAINS = 0x80
};

class BEnumerateDomains {
public:
	BEnumerateDomains(enum_type type, uint32 interfaceIndex,
		BMessage* message, BHandler* handler);
	virtual ~BEnumerateDomains();
	
	status_t InitCheck() const;

private:
	status_t		fError;
	BInvoker*	 	fInvoker;
};

#endif	// _ENUMERATEDOMAINS_H_
