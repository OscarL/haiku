/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 */
#ifndef _TEXTRECORD_H_
#define _TEXTRECORD_H_


// This class represents A DNS TXT Record, which is commonly used
// in DNS-SD service registering and resolving.
// BTextRecord uses DNS-SD C API to create and parse a TXT Record.

#include <SupportDefs.h>

class BTextRecord {
public:
	BTextRecord();
	BTextRecord(const uint8* data, uint16 length, status_t* error);
	virtual ~BTextRecord();
	
	status_t Put(const char* key,
		const void* value, uint8 size, bool replace = true);
	status_t Get(const char* key,
		void* value, uint8* size) const;
	status_t Remove(const char* key);
	
	bool ContainsKey(const char* key) const;
	
	status_t ItemAt(uint16 index,
		char* key, uint16 keyLength,
		void* value, uint8* valueLength) const;
	
	uint16 Size() const;

	void GetRawBytes(const void** buffer, uint16* bufferSize) const;

private:
	class TextRecordPrivate;
	
	TextRecordPrivate* fRecord;
};

#endif	// _TEXTRECORD_H_
