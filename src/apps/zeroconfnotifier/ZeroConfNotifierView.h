/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */
#ifndef _ZEROCONFNOTIFIERVIEW_H_
#define _ZEROCONFNOTIFIERVIEW_H_


#include <SupportDefs.h>
#include <View.h>

class BList;
class BMessage;
class BPoint;

class BServiceBrowser;

class IPMessage;
class IPConnection;

class ZeroConfNotifierView : public BView {
public:
	ZeroConfNotifierView();
	ZeroConfNotifierView(BMessage* archive);
	virtual ~ZeroConfNotifierView();
	
	virtual void AttachedToWindow();
	virtual void DetachedFromWindow();
	
	virtual void MessageReceived(BMessage* message);
	virtual void MouseDown(BPoint where);
	
	virtual status_t Archive(BMessage* archive, bool deep = true) const;
	static ZeroConfNotifierView* Instantiate(BMessage* archive);
	
	void StartBrowsers(BList* serviceTypes);
	
	BList* TypeStringList() const { return fTypeStrings; }
	
private:
	BList*				fBrowserList;
	
	BList*				fTypeStrings;
	BMessage*			fSettingMessage;
	
	IPMessage*			fPopupMessage;
	IPConnection*		fConnection;
	
	status_t			_ReadSettings();
	status_t			_WriteSettings();
};

#endif	// _ZEROCONFNOTIFIERVIEW_H_
