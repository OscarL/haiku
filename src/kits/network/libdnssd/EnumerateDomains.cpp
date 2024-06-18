/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "EnumerateDomains.h"

#include <new>

#include <Invoker.h>
#include <SupportDefs.h>

#include <dns_sd.h>

#include "ServiceDiscoveryRoster.h"

using std::nothrow;
using BPrivate::BServiceDiscoveryRoster;

namespace BPrivate {

class ServiceEnumeratePrivate : public BInvoker {
public:
	ServiceEnumeratePrivate(enum_type type, uint32 interfaceIndex,
		BMessage* message, BHandler* handler);

	virtual ~ServiceEnumeratePrivate();

private:
	friend class BEnumerateDomains;

	DNSServiceRef 				fServiceRef;
	BServiceDiscoveryRoster* 	fRoster;
	status_t 					fError;
};

}

using BPrivate::ServiceEnumeratePrivate;


// #pragma mark -


ServiceEnumeratePrivate::ServiceEnumeratePrivate(enum_type type,
	uint32 interfaceIndex, BMessage* message, BHandler* handler)
	:
	BInvoker(message, handler),
	fError(B_NO_INIT)
{
	DNSServiceErrorType dnsError;
	
	fRoster = BServiceDiscoveryRoster::Roster(&dnsError);
	if (dnsError != kDNSServiceErr_NoError) {
		fError = B_ERROR;
		return;
	}
	
	if (type == B_BROWSE_DOMAINS) {
		dnsError = fRoster->EnumerateDomains(&fServiceRef,
			kDNSServiceFlagsBrowseDomains, interfaceIndex, this);
	}
	else if (type == B_REGISTRATION_DOMAINS) {
		dnsError = fRoster->EnumerateDomains(&fServiceRef,
			kDNSServiceFlagsRegistrationDomains, interfaceIndex, this);
	}
	
	if (dnsError != kDNSServiceErr_NoError) {
		fError = B_ERROR;
		return;
	}
	
	fError = B_OK;
}


ServiceEnumeratePrivate::~ServiceEnumeratePrivate()
{
	if (fError == B_OK)
		fRoster->ServiceStop(fServiceRef, this);
}


//# pragma mark -


BEnumerateDomains::BEnumerateDomains(enum_type type,
	uint32 interfaceIndex, BMessage* message, BHandler* handler)
	:
	fError(B_NO_INIT),
	fInvoker(NULL)
{
	 ServiceEnumeratePrivate* enumerate = new(nothrow) ServiceEnumeratePrivate(
	 	type, interfaceIndex, message, handler);
	if (enumerate == NULL) {
		fError = B_NO_MEMORY;
		return;
	}
	if (enumerate->fError != B_OK) {
		fError = enumerate->fError;
		return;
	}
	
	fInvoker = enumerate;
	fError = B_OK;
}


BEnumerateDomains::~BEnumerateDomains()
{
	delete fInvoker;
}


status_t
BEnumerateDomains::InitCheck() const
{
	return fError;
}
