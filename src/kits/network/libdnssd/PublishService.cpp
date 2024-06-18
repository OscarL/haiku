/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "PublishService.h"

#include <new>

#include <Invoker.h>

#include <dns_sd.h>

#include "ServiceDiscoveryRoster.h"
#include "TextRecord.h"

using std::nothrow;
using BPrivate::BServiceDiscoveryRoster;

namespace BPrivate {

class PublishServicePrivate : public BInvoker {
public:
	PublishServicePrivate(bool autoRename, uint32 interfaceIndex,
		const char* name, const char* type, const char* domain,
		const char* host, uint16 port,
		BTextRecord* record,
		BMessage* message, BHandler* handler);
	virtual ~PublishServicePrivate();
	
private:
	friend class BPublishService;
	
	DNSServiceRef 				fServiceRef;
	BServiceDiscoveryRoster* 	fRoster;
	status_t 					fInitError;
	
	char*						fName;
	char*						fType;
	char*						fDomain;
};

}

using BPrivate::PublishServicePrivate;


// #pragma mark -


PublishServicePrivate::PublishServicePrivate(
	bool autoRename, uint32 interfaceIndex,
	const char* name, const char* type, const char* domain,
	const char* host, uint16 port,
	BTextRecord* record,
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
	
	const void* txtRecord;
	uint16_t txtLength;
	if (record == NULL) {
		txtRecord = NULL;
		txtLength = 0;
	} else 
		record->GetRawBytes(&txtRecord, &txtLength);
	
	dnsError = fRoster->ServiceRegister(&fServiceRef,
		 autoRename?0:kDNSServiceFlagsNoAutoRename, interfaceIndex,
		 name, type, domain,
		 host, port,
		 txtLength, txtRecord,
		 this);
	if (dnsError != kDNSServiceErr_NoError) {
		fInitError = B_ERROR;
		return;
	}
	
	fInitError = B_OK;
}


PublishServicePrivate::~PublishServicePrivate()
{
	if (fInitError == B_OK)
		fRoster->ServiceStop(fServiceRef, this);
}


// #pragma mark -


BPublishService::BPublishService(
	bool autoRename, uint32 interfaceIndex,
	const char* name, const char* type, const char* domain,
	const char* host, uint16 port,
	BTextRecord* record,
	BMessage* message, BHandler* handler)
	:
	fInitError(B_NO_INIT),
	fInvoker(NULL)
{
	PublishServicePrivate* publish = new(nothrow) PublishServicePrivate(
		autoRename, interfaceIndex,	name, type, domain, host, port,
		record, message, handler);
	if (publish == NULL) {
		fInitError = B_NO_MEMORY;
		return;
	}
	if (publish->fInitError != B_OK) {
		fInitError = publish->fInitError;
		return;
	}
	
	fInvoker = publish;
	fInitError = B_OK;
}


BPublishService::~BPublishService()
{
	delete fInvoker;
}


status_t
BPublishService::InitCheck() const
{
	return fInitError;
}


const char*
BPublishService::Name() const
{
	return static_cast<PublishServicePrivate*>(fInvoker)->fName;
}


const char*
BPublishService::Type() const
{
	return static_cast<PublishServicePrivate*>(fInvoker)->fType;
}


const char*
BPublishService::Domain() const
{
	return static_cast<PublishServicePrivate*>(fInvoker)->fDomain;
}
