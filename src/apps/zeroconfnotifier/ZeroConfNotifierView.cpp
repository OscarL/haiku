/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "ZeroConfNotifierView.h"

#include <Alert.h>
#include <Archivable.h>
#include <Deskbar.h>
#include <File.h>
#include <FindDirectory.h>
#include <List.h>
#include <MenuItem.h>
#include <Message.h>
#include <Path.h>
#include <Point.h>
#include <PopUpMenu.h>

#include <libinfopopper/IPConnection.h>
#include <libinfopopper/IPMessage.h>

#include "ServiceBrowser.h"
#include "PrefWindow.h"

extern const char* kDeskbarItemName;
extern const char* kSignature;

static const char* kClassName = "ZeroConfNotifierView";

enum {
	kMsgBrowsing = 'brow',
	kMsgOpenPreferences = 'pref',
	kMsgSettingsFile = 'file'
};


ZeroConfNotifierView::ZeroConfNotifierView()
	:
	BView(BRect(0, 0, 15, 15), kDeskbarItemName,
		B_FOLLOW_LEFT | B_FOLLOW_TOP, B_WILL_DRAW | B_FRAME_EVENTS),
	fBrowserList(NULL),
	fTypeStrings(NULL),
	fSettingMessage(NULL),
	fPopupMessage(NULL),
	fConnection(NULL)
{
}


ZeroConfNotifierView::ZeroConfNotifierView(BMessage* archive)
	:
	BView(archive),
	fBrowserList(NULL),
	fTypeStrings(NULL),
	fSettingMessage(NULL),
	fPopupMessage(NULL),
	fConnection(NULL)
{
}


ZeroConfNotifierView::~ZeroConfNotifierView()
{
}


void
ZeroConfNotifierView::AttachedToWindow()
{
	BView::AttachedToWindow();

	fSettingMessage = new BMessage();
	if (_ReadSettings() != B_OK) {
		BList* list = new BList();
		list->AddItem(const_cast<char*>("_http._tcp"));
		list->AddItem(const_cast<char*>("_ftp._tcp"));
		list->AddItem(const_cast<char*>("_presence._tcp"));
		StartBrowsers(list);
	}
	
	fPopupMessage = new IPMessage();
	fConnection = new IPConnection();
}


void
ZeroConfNotifierView::DetachedFromWindow()
{
	if (fBrowserList != NULL) {
		BServiceBrowser** browsers
			= static_cast<BServiceBrowser**>(fBrowserList->Items());
		for (int32 i = 0; i < fBrowserList->CountItems(); i++)
			delete browsers[i];
	}
	delete fBrowserList;
	
	_WriteSettings();
	delete fTypeStrings;
	
	delete fConnection;
	delete fPopupMessage;
	delete fSettingMessage;
}


void
ZeroConfNotifierView::MessageReceived(BMessage* message)
{
	message->PrintToStream();
	switch (message->what) {
		case kMsgBrowsing:
		{
			fPopupMessage->Application("ZeroConfNotifier");
						
			uint32 dataType;
			int32 count;
			if (message->GetInfo("name", &dataType, &count) != B_OK
				|| dataType != B_STRING_TYPE)
				break;
			
			bool add;
			BString name;
			BString type;
			BString content("Name: ");
			
			for (int32 i = 0; i < count; i++) {
				message->FindBool("add", i, &add);
				message->FindString("name", i, &name);
				message->FindString("type", i, &type);
				
				if (add)
					fPopupMessage->Title("Service Found");
				else
					fPopupMessage->Title("Service Gone");
				content += name;
				content += " Protocol: ";
				content += type;
				fPopupMessage->Content(content.String());
				fConnection->Send(fPopupMessage);
			}
			
			break;
		}
		case kMsgOpenPreferences:
			new PrefWindow(this);
			break;
		case B_ABOUT_REQUESTED:
		{
			break;
		}
		case B_QUIT_REQUESTED:
			BDeskbar().RemoveItem(kDeskbarItemName);
			break;
		default:
			BView::MessageReceived(message);
	}
}


void
ZeroConfNotifierView::MouseDown(BPoint where)
{
	BPopUpMenu* menu = new BPopUpMenu("", false, false);
	menu->SetAsyncAutoDestruct(true);
	menu->SetFont(be_plain_font);
	
	menu->AddItem(new BMenuItem("Settings" B_UTF8_ELLIPSIS,
		new BMessage(kMsgOpenPreferences)));
	menu->AddItem(new BMenuItem("Quit", new BMessage(B_QUIT_REQUESTED)));
	
	menu->SetTargetForItems(this);
	
	ConvertToScreen(&where);
	menu->Go(where, true, true, true);
}


status_t
ZeroConfNotifierView::Archive(BMessage* archive, bool deep) const
{
	status_t status = BView::Archive(archive, deep);
	if (status == B_OK)
		status = archive->AddString("add_on", kSignature);
	if (status == B_OK)
		status = archive->AddString("class", kClassName);
	
	return status;
}


ZeroConfNotifierView*
ZeroConfNotifierView::Instantiate(BMessage* archive)
{
	if (validate_instantiation(archive, kClassName))
		return new ZeroConfNotifierView(archive);
	return NULL;
}


void
ZeroConfNotifierView::StartBrowsers(BList* serviceTypes)
{
	if (fBrowserList != NULL) {
		BServiceBrowser** browsers
			= static_cast<BServiceBrowser**>(fBrowserList->Items());
		for (int32 i = 0; i < fBrowserList->CountItems(); i++)
			delete browsers[i];
		delete fBrowserList;
	}
	
	delete fTypeStrings;
	fTypeStrings = serviceTypes;
	fBrowserList = new BList();
	BServiceBrowser* browser;
	for (int32 i = 0; i < serviceTypes->CountItems(); i++) {
		browser = new BServiceBrowser(0,
			static_cast<char*>(serviceTypes->ItemAt(i)),
			"local", new BMessage(kMsgBrowsing), this);
		if (browser->InitCheck() != B_OK) {
			delete browser;
			continue;
		}
		fBrowserList->AddItem(browser);
	}
}


status_t
ZeroConfNotifierView::_ReadSettings()
{
	BPath path;
	BFile file;
	
	if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) != B_OK)
		return B_ERROR;
	path.Append("ZeroConfNotifier");
	
	file.SetTo(path.Path(), B_READ_ONLY);
	if (file.InitCheck() != B_OK)
		return B_ERROR;
	
	if (fSettingMessage->Unflatten(&file) != B_OK)
		return B_ERROR;
	if (fSettingMessage->what != kMsgSettingsFile)
		return B_ERROR;
	
	uint32 dataType;
	int32 count;
	if (fSettingMessage->GetInfo("type", &dataType, &count) != B_OK
		|| dataType != B_STRING_TYPE)
		return B_ERROR;
	
	BList* types = new BList();
	const char* string;
	for (int32 i = 0; i < count; i++) {
		fSettingMessage->FindString("type", i, &string);
		types->AddItem(const_cast<char*>(string));
	}
	
	StartBrowsers(types);
	return B_OK;
}


status_t
ZeroConfNotifierView::_WriteSettings()
{
	fSettingMessage->what = kMsgSettingsFile;
	fSettingMessage->MakeEmpty();
	for (int32 i = 0; i < fTypeStrings->CountItems(); i++) {
		if(fSettingMessage->AddString("type",
			static_cast<char*>(fTypeStrings->ItemAt(i))) != B_OK)
				return B_ERROR;
	}

	BPath path;
	if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) != B_OK)
		return B_ERROR;
	path.Append("ZeroConfNotifier");
	
	BFile file;
	file.SetTo(path.Path(), B_WRITE_ONLY| B_ERASE_FILE| B_CREATE_FILE);
	if (file.InitCheck() != B_OK)
		return B_ERROR;
	
	if (fSettingMessage->Flatten(&file) != B_OK)
		return B_ERROR;
	
	return B_OK;
}


extern "C" BView*
instantiate_deskbar_item(void)
{
	return new ZeroConfNotifierView();
}
