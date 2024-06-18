/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "ServiceBrowser.h"

#include <new>

#include <Invoker.h>
#include <SupportDefs.h>

#include <dns_sd.h>

#include "ServiceDiscoveryRoster.h"

using std::nothrow;
using BPrivate::BServiceDiscoveryRoster;

namespace BPrivate {

class ServiceBrowserPrivate : public BInvoker {
public:
	ServiceBrowserPrivate(uint32 interfaceIndex,
		const char* type, const char* domain,
		BMessage* message, BHandler* handler);
	virtual ~ServiceBrowserPrivate();

private:
	friend class BServiceBrowser;

	DNSServiceRef 				fServiceRef;
	BServiceDiscoveryRoster* 	fRoster;
	status_t 					fError;
};

}

using BPrivate::ServiceBrowserPrivate;


// #pragma mark -


ServiceBrowserPrivate::ServiceBrowserPrivate(uint32 interfaceIndex,
	const char* type, const char* domain, BMessage* message, BHandler* handler)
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
	
	dnsError = fRoster->ServiceBrowse(&fServiceRef,
		 0, interfaceIndex, type, domain, this);
	if (dnsError != kDNSServiceErr_NoError) {
		fError = B_ERROR;
		return;
	}
	
	fError = B_OK;
}


ServiceBrowserPrivate::~ServiceBrowserPrivate()
{
	if (fError == B_OK)
		fRoster->ServiceStop(fServiceRef, this);
}


//# pragma mark -


BServiceBrowser::BServiceBrowser(uint32 interfaceIndex,
	const char* type, const char* domain,
	BMessage* message, BHandler* handler)
	:
	fError(B_NO_INIT),
	fInvoker(NULL)
{
	ServiceBrowserPrivate* browser = new(nothrow) ServiceBrowserPrivate(
		interfaceIndex,	type, domain, message, handler);
	if (browser == NULL) {
		fError = B_NO_MEMORY;
		return;
	}
	if (browser->fError != B_OK) {
		fError = browser->fError;
		return;
	}
	
	fInvoker = browser;
	fError = B_OK;
}


BServiceBrowser::~BServiceBrowser()
{
	delete fInvoker;
}


status_t
BServiceBrowser::InitCheck() const
{
	return fError;
}
