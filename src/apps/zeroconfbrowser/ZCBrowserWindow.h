/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */
#ifndef ZC_BROWSER_WINDOW_H
#define ZC_BROWSER_WINDOW_H


#include <Window.h>

#include <HashMap.h>
#include <HashString.h>

class BListItem;
class BMessage;
class BOutlineListView;
class BServiceBrowser;
class BStringItem;

class ZCBrowserWindow : public BWindow {
public:
	ZCBrowserWindow();
	virtual ~ZCBrowserWindow();
	
	virtual void MessageReceived(BMessage* message);
	
private:
	BOutlineListView* fOutlineList;
	BStringItem* fRootItem;
	
	BServiceBrowser* fServiceBrowser;
	
	typedef HashMap<HashString, BServiceBrowser*> StringBrowserMap;
	StringBrowserMap* fMap;	
	
	void _AddTypeItem(const char* type);
	void _RemoveTypeItem(const char* type);
	
	void _AddNameItem(const char* type, const char* name);
	void _RemoveNameItem(const char* type, const char* name);
	
	static BListItem* _List(BListItem* _item, void* data);
};

#endif
