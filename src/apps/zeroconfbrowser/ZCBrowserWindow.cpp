/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "ZCBrowserWindow.h"

#include <stdio.h>

#include <Alert.h>
#include <Button.h>
#include <Font.h>
#include <GroupLayout.h>
#include <GroupLayoutBuilder.h>
#include <Message.h>
#include <Messenger.h>
#include <Rect.h>
#include <OutlineListView.h>
#include <Screen.h>
#include <ScrollView.h>
#include <ServiceBrowser.h>
#include <String.h>
#include <StringItem.h>

#include <HashMap.h>
#include <HashString.h>

#include "ZCBrowserApp.h"

using BPrivate::HashMap;
using BPrivate::HashString;

enum {
	kMsgStart = 'STAR',
	kMsgBrowseAll = 'BRAL',
	kMsgBrowseOne = 'BRON'
};


ZCBrowserWindow::ZCBrowserWindow()
	:
	BWindow(BRect(0, 0, 1, 1), "ZeroConf Browser",
		B_TITLED_WINDOW, B_ASYNCHRONOUS_CONTROLS | B_AUTO_UPDATE_SIZE_LIMITS
			| B_QUIT_ON_WINDOW_CLOSE),
	fServiceBrowser(NULL),
	fMap(NULL)
{
	BRect rect;
	float width, height;
	
	be_plain_font->GetBoundingBoxesAsGlyphs("M", 1, B_SCREEN_METRIC, &rect);
	width = rect.Width() * 40;
	height = rect.Height() * 40;
	
	fRootItem = new BStringItem("local");
	fOutlineList = new BOutlineListView("List View");
	fOutlineList->SetExplicitMinSize(BSize(width, height));
	
	BScrollView* scrollView = new BScrollView("Scroll View", fOutlineList,
		0, false, true);
	
	SetLayout(new BGroupLayout(B_VERTICAL));
	
	AddChild(scrollView);
	
	MoveTo(100, 100);
	
	fMap = new StringBrowserMap();
}


ZCBrowserWindow::~ZCBrowserWindow()
{
	delete fServiceBrowser;
	
	StringBrowserMap::Iterator it = fMap->GetIterator(); 
	BServiceBrowser* browser;
	while(it.HasNext()) {
		browser = *it.NextValue();
		delete browser;		
	}
	delete fMap;
}


void
ZCBrowserWindow::MessageReceived(BMessage* message)
{
	message->PrintToStream();
	switch (message->what) {
		case kMsgStart:
		{
			// Request a list of available services for browsing here.
			if (fServiceBrowser == NULL) {
				fServiceBrowser = new BServiceBrowser(0,
					"_services._dns-sd._udp", "local",
					new BMessage(kMsgBrowseAll), this);
				if (fServiceBrowser == NULL
					|| fServiceBrowser->InitCheck() != B_OK) {
					BAlert* alert = new BAlert("Error",
						"Failed to start a service browser.", "OK", NULL, NULL,
						B_WIDTH_AS_USUAL, B_STOP_ALERT);
						
					alert->Go();
					break;
				}
				fOutlineList->MakeEmpty();
				fOutlineList->AddItem(fRootItem);
			}
			break;
		}
		case kMsgBrowseAll:
		{
			//A list of services is received here.
			uint32 dataType;
			int32 count;
			if (message->GetInfo("name", &dataType, &count) != B_OK
				|| dataType != B_STRING_TYPE)
				break;
			
			bool add;
			BString name;
			BString type;
			BString domain;
			int32 dot;
			
			BServiceBrowser* browser;
			
			// For each service, we start a browser for it.
			for (int32 i = 0; i < count; i++) {
				message->FindBool("add", i, &add);
				message->FindString("name", i, &name);
				message->FindString("type", i, &type);
			
				printf("%s, %s, %s\n", name.String(), type.String(),
				domain.String());
				dot = type.FindFirst('.');
				domain.SetTo(type.String() + dot + 1);
				type.Truncate(dot);
				name += '.';
				type.Prepend(name);
				printf("%s, %s, %s\n", name.String(), type.String(),
					domain.String());
				
				if (add) {
					browser = new BServiceBrowser(0, type.String(),
						domain.String(), new BMessage(kMsgBrowseOne), this);
					if (browser->InitCheck() != B_OK) {
						delete browser;
						browser = NULL;
						continue;
					}
					fMap->Put(HashString(type.String()), browser);
					_AddTypeItem(type.String());
				} else {
					_RemoveTypeItem(type.String());
					browser = fMap->Remove(HashString(type.String()));
					delete browser;
					browser = NULL;
				}
			}

			break;
		}
		case kMsgBrowseOne:
		{
			uint32 dataType;
			int32 count;
			if (message->GetInfo("name", &dataType, &count) != B_OK
				|| dataType != B_STRING_TYPE)
				break;
			
			bool add;
			const char* name;
			const char* type;
			for (int i = 0; i < count; i++) {
				message->FindBool("add", i, &add);
				message->FindString("name", i, &name);
				message->FindString("type", i, &type);
				
				puts(name);
				puts(type);
				
				if (add)
					_AddNameItem(type, name);
				else
					_RemoveNameItem(type, name);
			}
			
			break;
		}
		default:
			BWindow::MessageReceived(message);
			break;
	}
}


void
ZCBrowserWindow::_AddTypeItem(const char* type)
{
	BListItem* item = fOutlineList->EachItemUnder(fRootItem, true,
		ZCBrowserWindow::_List, const_cast<char*>(type));
	
	if (item == NULL)
		fOutlineList->AddUnder(new BStringItem(type), fRootItem);
}


void
ZCBrowserWindow::_RemoveTypeItem(const char* type)
{
	BListItem* item = fOutlineList->EachItemUnder(fRootItem, true,
		ZCBrowserWindow::_List, const_cast<char*>(type));
		
	if (item != NULL)
		fOutlineList->RemoveItem(item);
}


void
ZCBrowserWindow::_AddNameItem(const char* type, const char* name)
{
	BListItem* item = fOutlineList->EachItemUnder(fRootItem, true,
		ZCBrowserWindow::_List, const_cast<char*>(type));
	printf("%p\n", item);
	if (item != NULL)
		printf("%d\n",fOutlineList->AddUnder(new BStringItem(name), item));
}


void
ZCBrowserWindow::_RemoveNameItem(const char* type, const char* name)
{
	BListItem* item = fOutlineList->EachItemUnder(fRootItem, true,
		ZCBrowserWindow::_List, const_cast<char*>(type));
		
	if (item != NULL) {
		BListItem* nameItem = fOutlineList->EachItemUnder(item, true,
			ZCBrowserWindow::_List, const_cast<char*>(name));
		fOutlineList->RemoveItem(nameItem);
	}
}


BListItem*
ZCBrowserWindow::_List(BListItem* _item, void* data)
{
	const char* itemString = static_cast<BStringItem*>(_item)->Text();
	char* typeString = static_cast<char*>(data);
	
	if (!strncmp(itemString, typeString, strlen(itemString)))
		return _item;
	
	return NULL;
}
