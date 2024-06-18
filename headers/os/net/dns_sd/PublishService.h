/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 */
#ifndef _PUBLISHSERVICE_H_
#define _PUBLISHSERVICE_H_


// Class BPublishService is a wrapper of the DNS-SD API
// function DNSServiceRegister(). Some of their parameters are identical.

// Instead of using a callback function for asynchronous events,
// this wrapper uses the messaging system of Haiku.
// - The BMessage is the message you want BPublishService to send out.
// - The BHandler is the target that receives the messages mentioned above.
// Note that these two parameters are used to initialize a BInvoker, so
// the ownership of the BMessage is taken over and it will be deleted for
// you when no longer needed.

// The messages sent out are containing the following fields:
// - The "add" field (B_BOOL_TYPE)
// - The "name" field (B_STRING_TYPE)
// - The "type" field (B_STRING_TYPE)
// - The "domain" field (B_STRING_TYPE)
// - Other fields you supplied when you passed in the BMessage argument.
// Note 1: There may be more than one item in a field.
// Note 2: You can take a look at DNSServiceRegisterReply() in dns_sd.h
// for what these fields mean.

// Please refer to the comments of the corresponding functions in dns_sd.h
// for more information.

// Note: Currently record manipulations (Add, Update and Remove) are not
// implemented.

#include <SupportDefs.h>

class BHandler;
class BInvoker;
class BMessage;
class BTextRecord;

class BPublishService {
public:
	BPublishService(bool autoRename, uint32 interfaceIndex,
		const char* name, const char* type, const char* domain,
		const char* host, uint16 port,
		BTextRecord* record,
		BMessage* message, BHandler* handler);
	virtual ~BPublishService();
	
	status_t InitCheck() const;

	//status_t AddRecord();
	//status_t UpdateRecord();
	//status_t RemoveRecord();
	
	// These functions are reserved for future use.
	const char*				Name() const;
	const char*				Type() const;
	const char*				Domain() const;

private:
	status_t				fInitError;
	BInvoker*				fInvoker;
};

#endif	// _PUBLISHSERVICE_H_
