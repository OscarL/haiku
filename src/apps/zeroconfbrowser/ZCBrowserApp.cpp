/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */


#include "ZCBrowserApp.h"

#include <stdio.h>
#include <stdlib.h>

#include <Invoker.h>
#include <Message.h>
#include <Messenger.h>

#include "ZCBrowserWindow.h"

enum {
	kMsgStart = 'STAR'
};

ZCBrowserApp::ZCBrowserApp()
	:
	BApplication("application/x-vnd.haiku.ZeroConfBrowser")
{
	fWindow = new ZCBrowserWindow();
}


void
ZCBrowserApp::ReadyToRun()
{
	fWindow->Show();
	BMessenger messenger(fWindow);
	messenger.SendMessage(kMsgStart);
}


int
main()
{
	ZCBrowserApp app;
	app.Run();
	return 0;
}
