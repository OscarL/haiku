/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */
#ifndef _SERVICEDISCOVERYROSTER_H_
#define _SERVICEDISCOVERYROSTER_H_


// This is a wrapper of libdns_sd.so.
// It provides DNS Service Discovery functionality in Haiku style.

#include <OS.h>

#include <dns_sd.h>

class BList;
class BLocker;
class BInvoker;

namespace BPrivate {

class BServiceDiscoveryRoster {
public:
	static BServiceDiscoveryRoster* Roster(DNSServiceErrorType* outError);
	
	DNSServiceErrorType EnumerateDomains(DNSServiceRef* ref,
		DNSServiceFlags flags, uint32_t interfaceIndex,
		BInvoker* enumerate);
	
	DNSServiceErrorType ServiceRegister(DNSServiceRef* ref,
    	DNSServiceFlags flags, uint32_t interfaceIndex,
    	const char* name, const char* type, const char* domain,
    	const char* host, uint16_t port,
    	uint16_t txtLength, const void* txtRecord,
    	BInvoker* registerInvoker);
	
	DNSServiceErrorType ServiceBrowse(DNSServiceRef* ref,
		DNSServiceFlags flags, uint32_t interfaceIndex,
		const char* type, const char* domain,
		BInvoker* browser);
	
	DNSServiceErrorType ServiceResolve(DNSServiceRef* ref,
    	DNSServiceFlags flags, uint32_t interfaceIndex,
    	const char* name, const char* type, const char* domain,
    	BInvoker* resolver);
	
	void ServiceStop(DNSServiceRef ref, BInvoker* invoker);

private:
	BServiceDiscoveryRoster();
	virtual ~BServiceDiscoveryRoster();
	BServiceDiscoveryRoster(const BServiceDiscoveryRoster&);
	BServiceDiscoveryRoster& operator=(const BServiceDiscoveryRoster&);

	DNSServiceErrorType _AddInvoker(BInvoker* invoker);
	
	static void _EnumerateReply(DNSServiceRef ref,
		DNSServiceFlags flags, uint32_t interfaceIndex,
		DNSServiceErrorType errorCode, const char* domain, void* data);

	static void _RegisterReply(DNSServiceRef ref,
    	DNSServiceFlags flags, DNSServiceErrorType errorCode,
    	const char* name, const char* type, const char* domain, void* data);

	static void _BrowseReply(DNSServiceRef ref,
		DNSServiceFlags flags, uint32_t interfaceIndex,
		DNSServiceErrorType errorCode, const char* serviceName,
		const char* serviceType, const char* serviceDomain, void* data);

	static void _ResolveReply(DNSServiceRef ref,
		DNSServiceFlags flags, uint32_t interfaceIndex,
		DNSServiceErrorType errorCode, const char* fullname,
		const char* hostTarget, uint16_t port,
    	uint16_t txtLength, const unsigned char* txtRecord, void* data);
	
	static	int32						_Thread(void* data);
	//static	void						_SendAllMessages();

			thread_id					fThread;
			bool						fStopNow;
	
			DNSServiceRef				fSharedRef;
			BLocker*					fDnssdLocker;

			//BList*						fInvokerList;
			//BLocker*					fListLocker;

	static	DNSServiceErrorType			sError;
	static	BServiceDiscoveryRoster*	sInstance;
};

} // namespace BPrivate

#endif	// _SERVICEDISCOVERYROSTER_H_
