/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "ServiceDiscoveryRoster.h"

#include <new>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>

#include <Autolock.h>
#include <Invoker.h>
#include <List.h>
#include <Message.h>
#include <OS.h>

#include <dns_sd.h>

using std::nothrow;
using namespace BPrivate;


DNSServiceErrorType
BServiceDiscoveryRoster::sError = kDNSServiceErr_NoError;


BServiceDiscoveryRoster*
BServiceDiscoveryRoster::sInstance = NULL;


BServiceDiscoveryRoster::BServiceDiscoveryRoster()
	:
	fStopNow(false)
{
	fDnssdLocker = new(nothrow) BLocker();
	if (fDnssdLocker == NULL) {
		sError = kDNSServiceErr_NoMemory;
		return;
	}
	
	/*fListLocker = new(nothrow) BLocker();
	if (fListLocker == NULL) {
		sError = kDNSServiceErr_NoMemory;
		return;
	}
	
	fInvokerList = new(nothrow) BList(10);
	if (fInvokerList == NULL) {
		sError = kDNSServiceErr_NoMemory;
		return;
	}*/

	sError = DNSServiceCreateConnection(&fSharedRef);
	if (sError != kDNSServiceErr_NoError)
		return;
	
	fThread = spawn_thread(BServiceDiscoveryRoster::_Thread, "DNS-SD",
		B_NORMAL_PRIORITY, static_cast<void*>(this));
	if (fThread < B_OK) {
		sError = kDNSServiceErr_Unknown;
		return;
	}
	
	resume_thread(fThread);// Check return code of resume_thread here.
}


BServiceDiscoveryRoster::~BServiceDiscoveryRoster()
{
	fStopNow = true;
	DNSServiceRefDeallocate(fSharedRef);
	/*delete fInvokerList;
	delete fListLocker;*/
	delete fDnssdLocker;
}


BServiceDiscoveryRoster*
BServiceDiscoveryRoster::Roster(DNSServiceErrorType* outError)
{
	static BLocker locker;

	if (outError != NULL)
		*outError = kDNSServiceErr_NoError;
	
	if (locker.Lock()) {
		if (sInstance == NULL) {
			sInstance = new(nothrow) BServiceDiscoveryRoster();
			if (sInstance == NULL) {
				if (outError != NULL)
					*outError = kDNSServiceErr_NoMemory;
			} else if (sError != kDNSServiceErr_NoError) {
				delete sInstance;
				sInstance = NULL;
				if (outError != NULL)
					*outError = sError;
			}
		}
		locker.Unlock();
	} else {
		if (outError != NULL)
			*outError = kDNSServiceErr_Unknown;
		return NULL;
	}
	
	return sInstance;
}


// #pragma mark - Public Service functions


DNSServiceErrorType
BServiceDiscoveryRoster::EnumerateDomains(DNSServiceRef* ref,
	DNSServiceFlags flags, uint32_t interfaceIndex,
	BInvoker* enumerate)
{
	if (ref == NULL || enumerate == NULL)
		return kDNSServiceErr_BadParam;
	
	/*DNSServiceErrorType addError = _AddInvoker(enumerate);
	if (addError != kDNSServiceErr_NoError)
		return addError;*/
	
	flags |= kDNSServiceFlagsShareConnection;
	DNSServiceRef serviceRef = fSharedRef;
	void* invoker = static_cast<void*>(enumerate);
	
	if (fDnssdLocker->Lock()) {
		DNSServiceErrorType error
			= DNSServiceEnumerateDomains(&serviceRef, flags, interfaceIndex,
				BServiceDiscoveryRoster::_EnumerateReply, invoker);
		fDnssdLocker->Unlock();
		if (error != kDNSServiceErr_NoError) {
			/*if (fListLocker->Lock()) {
				fInvokerList->RemoveItem(invoker);
				fListLocker->Unlock();
			}*/
			return error;
		}
	} else
		return kDNSServiceErr_Unknown;
	
	*ref = serviceRef;
	return kDNSServiceErr_NoError;
}


DNSServiceErrorType
BServiceDiscoveryRoster::ServiceRegister(DNSServiceRef* ref,
   	DNSServiceFlags flags, uint32_t interfaceIndex,
   	const char* name, const char* type, const char* domain,
   	const char* host, uint16_t port,
   	uint16_t txtLength, const void* txtRecord,
   	BInvoker* registerInvoker)
{
	// registerInvoker can be null here.
	// This indicates the caller don't want to receive any asynchronous errors.
	if (ref == NULL)
		return kDNSServiceErr_BadParam;
	
	bool noCallback = registerInvoker == NULL;
	
	/*if (!noCallback) {
		DNSServiceErrorType addError = _AddInvoker(registerInvoker);
		if (addError != kDNSServiceErr_NoError)
			return addError;
	}*/
	
	flags |= kDNSServiceFlagsShareConnection;
	DNSServiceRef serviceRef = fSharedRef;
	void* invoker = static_cast<void*>(registerInvoker);
	
	if (fDnssdLocker->Lock()) {
		DNSServiceErrorType error
			= DNSServiceRegister(&serviceRef, flags, interfaceIndex,
				name, type, domain, host, port, txtLength, txtRecord,
				noCallback?NULL:BServiceDiscoveryRoster::_RegisterReply,
				invoker);
		fDnssdLocker->Unlock();
		if (error != kDNSServiceErr_NoError) {
			/*if (fListLocker->Lock()) {
				fInvokerList->RemoveItem(invoker);
				fListLocker->Unlock();
			}*/
			return error;
		}
	} else
		return kDNSServiceErr_Unknown;
	
	*ref = serviceRef;
	return kDNSServiceErr_NoError;
}


DNSServiceErrorType 
BServiceDiscoveryRoster::ServiceBrowse(DNSServiceRef* ref,
	DNSServiceFlags flags, uint32_t interfaceIndex,
	const char* type, const char* domain,
	BInvoker* browser)
{
	if (ref == NULL || browser == NULL)
		return kDNSServiceErr_BadParam;
	
	/*DNSServiceErrorType addError = _AddInvoker(browser);
	if (addError != kDNSServiceErr_NoError)
		return addError;*/
	
	flags |= kDNSServiceFlagsShareConnection;
	DNSServiceRef serviceRef = fSharedRef;
	void* invoker = static_cast<void*>(browser);
	
	if (fDnssdLocker->Lock()) {
		DNSServiceErrorType error
			= DNSServiceBrowse(&serviceRef, flags, interfaceIndex, type,
				domain, BServiceDiscoveryRoster::_BrowseReply, invoker);
		fDnssdLocker->Unlock();
		if (error != kDNSServiceErr_NoError) {
			/*if (fListLocker->Lock()) {
				fInvokerList->RemoveItem(invoker);
				fListLocker->Unlock();
			}*/
			return error;
		}
	} else
		return kDNSServiceErr_Unknown;
	
	*ref = serviceRef;
	return kDNSServiceErr_NoError;
}


DNSServiceErrorType
BServiceDiscoveryRoster::ServiceResolve(DNSServiceRef* ref,
    	DNSServiceFlags flags, uint32_t interfaceIndex,
    	const char* name, const char* type, const char* domain,
    	BInvoker* resolver)
{
	if (ref == NULL || resolver == NULL)
		return kDNSServiceErr_BadParam;
	
	/*DNSServiceErrorType addError = _AddInvoker(resolver);
	if (addError != kDNSServiceErr_NoError)
		return addError;*/
	
	flags |= kDNSServiceFlagsShareConnection;
	DNSServiceRef serviceRef = fSharedRef;
	void* invoker = static_cast<void*>(resolver);
	
	if (fDnssdLocker->Lock()) {
		DNSServiceErrorType error
			= DNSServiceResolve(&serviceRef, flags, interfaceIndex,	name,
				type, domain, BServiceDiscoveryRoster::_ResolveReply, invoker);
		fDnssdLocker->Unlock();
		if (error != kDNSServiceErr_NoError) {
			/*if (fListLocker->Lock()) {
				fInvokerList->RemoveItem(invoker);
				fListLocker->Unlock();
			}*/
			return error;
		}
	} else
		return kDNSServiceErr_Unknown;
	
	*ref = serviceRef;
	return kDNSServiceErr_NoError;
}


void
BServiceDiscoveryRoster::ServiceStop(DNSServiceRef ref, BInvoker* invoker)
{
	
	if (fDnssdLocker->Lock()) {
		DNSServiceRefDeallocate(ref);
		fDnssdLocker->Unlock();
	}
	
	/*if (fListLocker->Lock()) {
		fInvokerList->RemoveItem(invoker);
		fListLocker->Unlock();
	}*/
}


// #pragma mark -


/*DNSServiceErrorType
BServiceDiscoveryRoster::_AddInvoker(BInvoker* invoker)
{
	if (fListLocker->Lock()) {
		bool error = true;
		if (!fInvokerList->HasItem(invoker))
			error = fInvokerList->AddItem(invoker);
		fListLocker->Unlock();
		if (!error)
			return kDNSServiceErr_NoMemory;
	} else
		return kDNSServiceErr_Unknown;
	
	return kDNSServiceErr_NoError;
}*/


// #pragma mark - Callback functions


void
BServiceDiscoveryRoster::_EnumerateReply(DNSServiceRef ref,
	DNSServiceFlags flags, uint32_t interfaceIndex,
	DNSServiceErrorType errorCode, const char* domain, void* data)
{
	if (errorCode != kDNSServiceErr_NoError)
		return; // TODO: Send error here.
	
	BInvoker* enumerate = static_cast<BInvoker*>(data);
	BMessage message(*(enumerate->Message()));
	
	message.AddBool("add", (flags & kDNSServiceFlagsAdd) != 0);
	message.AddBool("default", (flags & kDNSServiceFlagsDefault) != 0);
	message.AddUInt32("interface", interfaceIndex);
	message.AddString("domain", domain);
	
	enumerate->Invoke(&message);
	/*if ((flags & kDNSServiceFlagsMoreComing) == 0)
		_SendAllMessages();*/
}


void
BServiceDiscoveryRoster::_RegisterReply(DNSServiceRef serviceRef,
   	DNSServiceFlags flags, DNSServiceErrorType errorCode,
   	const char* name, const char* type, const char* domain,
   	void* data)
{
	if (errorCode != kDNSServiceErr_NoError)
		return; // TODO: Send error here.
	
	BInvoker* reg = static_cast<BInvoker*>(data);
	BMessage message(*(reg->Message()));
	
	message.AddBool("add", (flags & kDNSServiceFlagsAdd) != 0);
	message.AddString("name", name);
	message.AddString("type", type);
	message.AddString("domain", domain);
	
	reg->Invoke(&message);
	/*if ((flags & kDNSServiceFlagsMoreComing) == 0)
		_SendAllMessages();*/
}


void
BServiceDiscoveryRoster::_BrowseReply(DNSServiceRef serviceRef,
	DNSServiceFlags flags, uint32_t interfaceIndex,
	DNSServiceErrorType errorCode, const char* serviceName,
	const char* serviceType, const char* serviceDomain, void* data)
{
	if (errorCode != kDNSServiceErr_NoError)
		return; // TODO: Send error here.

	BInvoker* browser = static_cast<BInvoker*>(data);
	BMessage message(*(browser->Message()));
	
	message.AddBool("add", (flags & kDNSServiceFlagsAdd) != 0);
	message.AddUInt32("interface", interfaceIndex);
	message.AddString("name", serviceName);
	message.AddString("type", serviceType);
	message.AddString("domain", serviceDomain);
	
	browser->Invoke(&message);
	/*if ((flags & kDNSServiceFlagsMoreComing) == 0)
		_SendAllMessages();*/
	
}


void
BServiceDiscoveryRoster::_ResolveReply(DNSServiceRef ref,
	DNSServiceFlags flags, uint32_t interfaceIndex,
	DNSServiceErrorType errorCode, const char* fullname,
	const char* host, uint16_t port,
   	uint16_t txtLength, const unsigned char* txtRecord, void* data)
{
	if (errorCode != kDNSServiceErr_NoError)
		return; // TODO: Send error here.

	BInvoker* resolver = static_cast<BInvoker*>(data);
	BMessage message(*(resolver->Message()));
	
	message.AddUInt32("interface", interfaceIndex);
	message.AddString("name", fullname);
	message.AddString("host", host);
	message.AddUInt16("port", ntohs(port));
	
	// TODO: Use class BTextRecord here.
	if (txtLength != 0)
		message.AddData("txt", B_RAW_TYPE, txtRecord, txtLength, false);
	
	resolver->Invoke(&message);	
	/*if ((flags & kDNSServiceFlagsMoreComing) == 0)
		_SendAllMessages();*/
}


// #pragma mark -


int32
BServiceDiscoveryRoster::_Thread(void* data)
{
	fd_set readFds;
	int fd;
	DNSServiceErrorType error;
	BServiceDiscoveryRoster* dnssd
		= static_cast<BServiceDiscoveryRoster*>(data);
	
	FD_ZERO(&readFds);

	fd = DNSServiceRefSockFD(dnssd->fSharedRef);
	FD_SET(fd, &readFds);
	
	while (!dnssd->fStopNow) {
		if (select(fd + 1, &readFds, NULL, NULL, NULL) != -1) {
			if (FD_ISSET(fd, &readFds)) {
				if (dnssd->fDnssdLocker->Lock()) {
					error = DNSServiceProcessResult(dnssd->fSharedRef);
					dnssd->fDnssdLocker->Unlock();
				} else
					return B_ERROR;
				if (error != kDNSServiceErr_NoError)
					return B_ERROR;
			}
		} else
			return B_ERROR;
	}
	return B_OK;
}


/*void
BServiceDiscoveryRoster::_SendAllMessages()
{
	if (sInstance->fListLocker->Lock()) {
		BInvoker** invokers
			= static_cast<BInvoker**>(sInstance->fInvokerList->Items());
		for (int i = 0; i < sInstance->fInvokerList->CountItems(); i++) {
			invokers[i]->Invoke();
		}
		sInstance->fListLocker->Unlock();
	}
}*/
