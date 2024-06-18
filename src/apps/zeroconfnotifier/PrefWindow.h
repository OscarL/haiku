/*
 * Copyright 2009 Haiku Inc. All rights reserved.
 * Distributed under the terms of the MIT License.
 *
 * Author(s):
 *				Ma Jie, china.majie at gmail
 */
#ifndef _PREFWINDOW_H_
#define _PREFWINDOW_H_


#include <Window.h>

class BListView;
class BMessage;
class BTextControl;

class ZeroConfNotifierView;

class PrefWindow : public BWindow {
public:
	PrefWindow(ZeroConfNotifierView* view);
	virtual ~PrefWindow();
	
	virtual void MessageReceived(BMessage* message);

private:
	BListView*				fListView;
	BTextControl*			fTextControl;
	ZeroConfNotifierView*	fView;
};

#endif	// _PREFWINDOW_H_
