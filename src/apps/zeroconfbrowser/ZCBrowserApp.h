/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */
#ifndef ZC_BROWSER_APP_H
#define ZC_BROWSER_APP_H


#include <Application.h>

class ZCBrowserWindow;

class ZCBrowserApp : public BApplication {
public:
	ZCBrowserApp();
	
	virtual void ReadyToRun();
		
private:
	ZCBrowserWindow* fWindow;
};

#endif
