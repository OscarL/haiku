/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "ServiceResolver.h"

#include <new>

#include <Invoker.h>

#include <dns_sd.h>

#include "ServiceDiscoveryRoster.h"

using std::nothrow;
using BPrivate::BServiceDiscoveryRoster;

namespace BPrivate {

class ServiceResolverPrivate : public BInvoker {
public:
	ServiceResolverPrivate(bool localQuery, uint32 interfaceIndex,
		const char* name, const char* type, const char* domain,
		BMessage* message, BHandler* handler);
	virtual ~ServiceResolverPrivate();

private:
	friend class BServiceResolver;
	
	DNSServiceRef 				fServiceRef;
	BServiceDiscoveryRoster* 	fRoster;
	status_t 					fInitError;
};

}

using BPrivate::ServiceResolverPrivate;


// #pragma mark -


ServiceResolverPrivate::ServiceResolverPrivate(
	bool localQuery, uint32 interfaceIndex,
	const char* name, const char* type, const char* domain,
	BMessage* message, BHandler* handler)
	:
	BInvoker(message, handler),
	fInitError(B_NO_INIT)
{
	DNSServiceErrorType dnsError;
	
	fRoster = BServiceDiscoveryRoster::Roster(&dnsError);
	if (dnsError != kDNSServiceErr_NoError) {
		fInitError = B_ERROR;
		return;
	}
	
	dnsError = fRoster->ServiceResolve(&fServiceRef,
		 localQuery?kDNSServiceFlagsForceMulticast:0, interfaceIndex,
		 name, type, domain, this);
	if (dnsError != kDNSServiceErr_NoError) {
		fInitError = B_ERROR;
		return;
	}
	
	fInitError = B_OK;
}


ServiceResolverPrivate::~ServiceResolverPrivate()
{
	if (fInitError == B_OK)
		fRoster->ServiceStop(fServiceRef, this);
}


// #pragma mark -


BServiceResolver::BServiceResolver(
	bool localQuery, uint32 interfaceIndex,
	const char* name, const char* type, const char* domain,
	BMessage* message, BHandler* handler)
	:
	fInitError(B_NO_INIT),
	fInvoker(NULL)
{
	ServiceResolverPrivate* resolver = new(nothrow) ServiceResolverPrivate(
		localQuery,	interfaceIndex, name, type, domain, message, handler);
	if (resolver == NULL) {
		fInitError = B_NO_MEMORY;
		return;
	}
	if (resolver->fInitError != B_OK) {
		fInitError = resolver->fInitError;
		return;
	}
	
	fInvoker = resolver;
	fInitError = B_OK;
}


BServiceResolver::~BServiceResolver()
{
	delete fInvoker;
}


status_t
BServiceResolver::InitCheck()
{
	return fInitError;
}
