/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include <stdio.h>

#include <Alert.h>
#include <Application.h>
#include <Deskbar.h>
#include <Entry.h>
#include <image.h>
#include <Window.h>

#include "ZeroConfNotifierView.h"

const char* kDeskbarItemName = "ZeroConfNotifier";
const char* kSignature = "application/x-vnd.Haiku-ZeroConfNotifier";

class ZeroConfNotifier : public BApplication {
public:
	ZeroConfNotifier();
	virtual ~ZeroConfNotifier();
	
	virtual void AboutRequested();
	virtual void ArgvReceived(int32 argc, char** argv);
	virtual void ReadyToRun();

private:
	bool fDebug;
};


ZeroConfNotifier::ZeroConfNotifier()
	:
	BApplication(kSignature),
	fDebug(false)
{
}


ZeroConfNotifier::~ZeroConfNotifier()
{
}


void
ZeroConfNotifier::AboutRequested()
{
}


void
ZeroConfNotifier::ArgvReceived(int32 argc, char** argv)
{
	if (argc == 2 && strcmp(argv[1], "-debug") == 0)
		fDebug = true;
}


void
ZeroConfNotifier::ReadyToRun()
{
	if (fDebug) {
		BWindow* window = new BWindow(BRect(0, 0, 100, 100),
			"ZeroConfNotifier", B_TITLED_WINDOW,
			B_ASYNCHRONOUS_CONTROLS | B_AUTO_UPDATE_SIZE_LIMITS
			| B_QUIT_ON_WINDOW_CLOSE);
		ZeroConfNotifierView* view = new ZeroConfNotifierView();
		window->AddChild(view);
		window->Show();
		return;
	}
	
	BDeskbar deskbar;
	
	if (!deskbar.IsRunning()) {
		Quit();
		return;
	}
	
	printf("%ld\n", deskbar.CountItems());
	if (deskbar.HasItem(kDeskbarItemName)) {
		BAlert* alert = new BAlert("",
			"ZeroConfNotifier is already in the Deskbar", "Okay");
		alert->Go();
		Quit();
		return;
	}
	
	BAlert* alert = new BAlert("",
		"Do you want ZeroConfNotifier to live in the Deskbar?",
		"Don't", "Install", NULL, B_WIDTH_AS_USUAL, B_WARNING_ALERT);
	alert->SetShortcut(0, B_ESCAPE);
	
	if (alert->Go() == 1) {
		image_info info;
		entry_ref ref;
		int32 cookie = 0;

		while (get_next_image_info(B_CURRENT_TEAM, &cookie, &info) == B_OK) {
			if (info.type == B_APP_IMAGE
				&& get_ref_for_path(info.name, &ref) == B_OK) {
				deskbar.AddItem(&ref);
				Quit();
				return;
			}
		}
	}
	
	Quit();
}


int
main()
{
	ZeroConfNotifier app;
	app.Run();
	return 0;
}
