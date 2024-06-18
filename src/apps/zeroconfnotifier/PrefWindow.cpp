/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "PrefWindow.h"

#include <Button.h>
#include <Font.h>
#include <GroupLayoutBuilder.h>
#include <List.h>
#include <ListView.h>
#include <Message.h>
#include <ScrollView.h>
#include <StringItem.h>
#include <TextControl.h>

#include "ZeroConfNotifierView.h"

enum {
	kMsgAdd = 'add_',
	kMsgRemove = 'remv',
	kMsgOk = 'ok__',
	kMsgCancel = 'cncl'
};

PrefWindow::PrefWindow(ZeroConfNotifierView* view)
	:
	BWindow(BRect(0, 0, 1, 1), "ZeroConfNotifier Settings",
		B_TITLED_WINDOW, B_ASYNCHRONOUS_CONTROLS | B_AUTO_UPDATE_SIZE_LIMITS),
	fView(view)
{
	BRect rect;
	be_plain_font->GetBoundingBoxesAsGlyphs("M", 1, B_SCREEN_METRIC, &rect);
	
	fListView = new BListView("");
	fListView->SetExplicitMinSize(
		BSize(rect.Width() * 25, rect.Height() * 30));
	
	BScrollView* scrollView = new BScrollView("", fListView, 0, false, true);
	
	fTextControl = new BTextControl("", "_daap._tcp", NULL);
	fTextControl->SetExplicitMinSize(
		BSize(rect.Width() * 15, rect.Height()));
	
	BButton* addButton = new BButton("<--Add", new BMessage(kMsgAdd));
	BButton* removeButton = new BButton("Remove", new BMessage(kMsgRemove));
	BButton* okButton = new BButton("Ok", new BMessage(kMsgOk));
	BButton* cancelButton = new BButton("Cancel", new BMessage(kMsgCancel));
	
	SetLayout(new BGroupLayout(B_VERTICAL));
	
	AddChild(BGroupLayoutBuilder(B_HORIZONTAL, 10)
		.AddGroup(B_VERTICAL, 10)
			.Add(scrollView)
		.End()
		.AddGroup(B_VERTICAL, 10)
			.SetInsets(0, 10, 10, 0)
			.AddGroup(B_VERTICAL, 10)
				.Add(fTextControl)
			.End()
			.AddGroup(B_VERTICAL, 10)
				.Add(addButton)
				.Add(removeButton)
				.Add(okButton)
				.Add(cancelButton)
				.AddGlue()
			.End()
		.End()
	);
	
	BList* list = fView->TypeStringList();
	for	(int32 i = 0; i < list->CountItems(); i++) {
		fListView->AddItem(
			new BStringItem(static_cast<char*>(list->ItemAt(i))));
	}
	
	Show();
}


PrefWindow::~PrefWindow()
{
}


void
PrefWindow::MessageReceived(BMessage* message)
{
	switch (message->what) {
		case kMsgAdd:
			fListView->AddItem(new BStringItem(fTextControl->Text()));
			break;
		case kMsgRemove:
		{
			int32 selected = fListView->CurrentSelection();
			if (selected >= 0)
				fListView->RemoveItem(selected);
			break;
		}
		case kMsgOk:
		{
			BList* list = new BList();
			const BListItem** items = fListView->Items();
			
			const BStringItem* stringItem;
			for (int32 i = 0; i < fListView->CountItems(); i++) {
				stringItem = static_cast<const BStringItem*>(items[i]);
				list->AddItem(const_cast<char*>(stringItem->Text()));
			}
			
			fView->StartBrowsers(list);
			//fall through
		}
		case kMsgCancel:
			if (Lock())
				Quit();
			break;
		default:
			BWindow::MessageReceived(message);
			break;
	}
}
