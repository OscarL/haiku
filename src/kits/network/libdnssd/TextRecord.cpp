/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "TextRecord.h"

#include <new>
#include <string.h>

#include <dns_sd.h>

using std::nothrow;

class BTextRecord::TextRecordPrivate {
public:
	TextRecordPrivate();
	TextRecordPrivate(const uint8_t* data, uint16_t length, status_t* error);
	virtual ~TextRecordPrivate();
	
	inline DNSServiceErrorType Put(const char* key,
		const void* value, uint8_t size, bool replace);
	inline DNSServiceErrorType Get(const char* key,
		void* value, uint8_t* size) const;
	inline DNSServiceErrorType Remove(const char* key);
	
	inline bool ContainsKey(const char* key) const;
	
	inline DNSServiceErrorType ItemAt(uint16_t index,
		char* key, uint16_t keyLength,
		void* value, uint8_t* valueLength) const;
	
	inline uint16_t Size() const;
	
	inline void GetRawBytes(const void** buffer, uint16_t* bufferSize) const;

private:
			TXTRecordRef		fRef;
			uint8_t*				fMyBuffer;
				// fMyBuffer is not a good name.
				// But it is indeed mine, not fRef's.
	
	const 	void*				fRefBuffer;
			uint16_t			fBufferSize;
};


// #pragma mark -


BTextRecord::TextRecordPrivate::TextRecordPrivate()
	:
	fMyBuffer(NULL)
{
	TXTRecordCreate(&fRef, 0, NULL);
}


BTextRecord::TextRecordPrivate::TextRecordPrivate(
	const uint8_t* data, uint16_t length, status_t* error)
	:
	fMyBuffer(NULL)
{
	uint8_t* buffer = new(nothrow) uint8_t[length];
	if (buffer == NULL) {
		if (error != NULL)
			*error = B_NO_MEMORY;
		return;
	}
		
	memcpy(buffer, data, length);
	TXTRecordCreate(&fRef, length, buffer);
	fMyBuffer = buffer;
	if (error != NULL)
		*error = B_OK;
}


BTextRecord::TextRecordPrivate::~TextRecordPrivate()
{
	TXTRecordDeallocate(&fRef);
	delete[] fMyBuffer;
}


inline DNSServiceErrorType
BTextRecord::TextRecordPrivate::Put(const char* key,
	const void* value, uint8_t size, bool replace)
{
	(void)replace; // not implemented
	
	DNSServiceErrorType error;
	error = TXTRecordSetValue(&fRef, key, size, value);
	
	if (error == kDNSServiceErr_NoError) {
		fRefBuffer = TXTRecordGetBytesPtr(&fRef);
		fBufferSize = TXTRecordGetLength(&fRef);
	}
	
	return error;
}


inline DNSServiceErrorType
BTextRecord::TextRecordPrivate::Get(const char* key,
	void* value, uint8_t* size) const
{
	// Do not pass in NULL parameters to test key existence.
	// Use TextRecordPrivate::ContainsKey() instead.
	if (value == NULL || size == NULL)
		return kDNSServiceErr_BadParam;
	
	uint8_t length;
	const void* ptr;
	
	// TXTRecordGetValuePtr() returns NULL when the key does not exist or
	// when the key is with no value.
	// To distinguish these, we use TXTRecordContainsKey() first.
	if (!TXTRecordContainsKey(fBufferSize, fRefBuffer, key))
		return kDNSServiceErr_NoSuchKey;
		
	ptr = TXTRecordGetValuePtr(fBufferSize, fRefBuffer, key, &length);
	if (ptr == NULL) {
		// The key exists with no value.
		*size = 0;
		return kDNSServiceErr_NoError;
	}
	
	if (length > *size)
		return kDNSServiceErr_NoMemory;
	memcpy(value, ptr, length);
	*size = length;
	return kDNSServiceErr_NoError;
}


inline DNSServiceErrorType
BTextRecord::TextRecordPrivate::Remove(const char* key)
{
	DNSServiceErrorType error;
	error = TXTRecordRemoveValue(&fRef, key);
	
	if (error == kDNSServiceErr_NoError)
		fBufferSize = TXTRecordGetLength(&fRef);
	
	return error;
}


inline bool
BTextRecord::TextRecordPrivate::ContainsKey(const char* key) const
{
	return TXTRecordContainsKey(fBufferSize, fRefBuffer, key);
}


inline DNSServiceErrorType
BTextRecord::TextRecordPrivate::ItemAt(uint16_t index,
	char* key, uint16_t keyLength, void* value, uint8_t* valueLength) const
{
	if (value == NULL || valueLength == NULL)
		return kDNSServiceErr_BadParam;
	
	const void* pointer;
	uint8_t size = *valueLength;
	DNSServiceErrorType error;
	
	error = TXTRecordGetItemAtIndex(fBufferSize, fRefBuffer, index,
		keyLength, key, &size, &pointer);
	if (error != kDNSServiceErr_NoError)
		return error;
	
	*valueLength = size;
	memcpy(value, pointer, size);
	return kDNSServiceErr_NoError;
}


inline uint16_t
BTextRecord::TextRecordPrivate::Size() const
{
	return TXTRecordGetCount(fBufferSize, fRefBuffer);
}


inline void
BTextRecord::TextRecordPrivate::GetRawBytes(const void** buffer,
	uint16_t* length) const
{
	if (buffer != NULL && length != NULL) {
		*buffer = fRefBuffer;
		*length = fBufferSize;
	}
}


// #pragma mark -


BTextRecord::BTextRecord()
	:
	fRecord(NULL)
{
	fRecord = new(nothrow) TextRecordPrivate();
}


BTextRecord::BTextRecord(const uint8* data, uint16_t length, status_t* error)
	:
	fRecord(NULL)
{
	fRecord = new(nothrow) TextRecordPrivate(data, length, error);
}


BTextRecord::~BTextRecord()
{
	delete fRecord;
}


status_t
BTextRecord::Put(const char* key,
	const void* value, uint8 size, bool replace)
{
	if (fRecord == NULL)
		return B_NO_INIT;
	
	DNSServiceErrorType error;
	error = fRecord->Put(key, value, size, replace);
	
	// Error code translation is needed here.
	if (error != kDNSServiceErr_NoError)
		return B_ERROR;
	return B_OK;
}


status_t
BTextRecord::Get(const char* key, void* value, uint8* size) const
{
	if (fRecord == NULL)
		return B_NO_INIT;
	
	DNSServiceErrorType error;
	error = fRecord->Get(key, value, size);
	
	// Error code translation is needed here.
	if (error != kDNSServiceErr_NoError)
		return B_ERROR;
	return B_OK;
}


status_t
BTextRecord::Remove(const char* key)
{
	if (fRecord == NULL)
		return B_NO_INIT;
	
	DNSServiceErrorType error;
	error = fRecord->Remove(key);
	
	// Error code translation is needed here.
	if (error != kDNSServiceErr_NoError)
		return B_ERROR;
	return B_OK;
}


bool
BTextRecord::ContainsKey(const char* key) const
{
	if (fRecord == NULL)
		return B_NO_INIT;
	
	DNSServiceErrorType error;
	error = fRecord->ContainsKey(key);
	
	// Error code translation is needed here.
	if (error != kDNSServiceErr_NoError)
		return B_ERROR;
	return B_OK;
}


status_t
BTextRecord::ItemAt(uint16 index, char* key, uint16 keyLength,
	void* value, uint8* valueLength) const
{
	if (fRecord == NULL)
		return B_NO_INIT;
	
	DNSServiceErrorType error;
	error = fRecord->ItemAt(index, key, keyLength, value, valueLength);
	
	// Error code translation is needed here.
	if (error != kDNSServiceErr_NoError)
		return B_ERROR;
	return B_OK;
}


uint16
BTextRecord::Size() const
{
	if (fRecord == NULL)
		return 0;
	
	return fRecord->Size();
}


void
BTextRecord::GetRawBytes(const void** buffer, uint16* length) const
{
	if (fRecord == NULL)
		return;
	
	fRecord->GetRawBytes(buffer, (uint16_t*)length);	
}
