/* PoorManAdvancedView.cpp
 *
 *	Philip Harrison
 *	Started: 5/12/2004
 *	Version: 0.1
 */

#include <Box.h>
#include <Catalog.h>
#include <LayoutBuilder.h>
#include <Locale.h>
#include <Message.h>

#include "constants.h"
#include "PoorManAdvancedView.h"
#include "PoorManWindow.h"
#include "PoorManApplication.h"


#undef B_TRANSLATION_CONTEXT
#define B_TRANSLATION_CONTEXT "PoorMan"


PoorManAdvancedView::PoorManAdvancedView(const char* name)
	:
	BView(name, B_WILL_DRAW, NULL)
{
	PoorManWindow* win;
	win = ((PoorManApplication*)be_app)->GetPoorManWindow();

	BBox* connectionOptions = new BBox(B_TRANSLATE("Connections"));
	connectionOptions->SetLabel(STR_BBX_CONNECTION);

	fMaxConnections = new StatusSlider("Max Slider", STR_SLD_LABEL,
		STR_SLD_STATUS_LABEL,
		new BMessage(MSG_PREF_ADV_SLD_MAX_CONNECTION), 1, 200);

	// labels below the slider 1 and 200
	fMaxConnections->SetLimitLabels("1", "200");
	SetMaxSimutaneousConnections(win->MaxConnections());

	BGroupLayout* connectionOptionsLayout = new BGroupLayout(B_VERTICAL, 0);
	connectionOptions->SetLayout(connectionOptionsLayout);

	BBox* zeroConfBox = new BBox("ZeroConf");
	zeroConfBox->SetLabel("ZeroConf Option");

	fZeroConf = new BCheckBox(B_TRANSLATE("ZeroConf CheckBox"),
		STR_CBX_ZEROCONF, new BMessage(MSG_PREF_ADV_CBX_PUBLISH_SERVICE));
	SetAdvertiseValue(win->AdvertiseService());

	fServiceName = new BTextControl(B_TRANSLATE("Service Name"),
		STR_TXT_SERVICE_NAME, NULL, NULL);
//	fServiceName->SetAlignment(B_ALIGN_RIGHT, B_ALIGN_LEFT);
//	fServiceName->SetDivider(100.0);
	fServiceName->SetText(win->AdvertiseServiceName());

	BGroupLayout* zeroConfLayout = new BGroupLayout(B_VERTICAL,
		B_USE_SMALL_SPACING);
	zeroConfBox->SetLayout(zeroConfLayout);

	BLayoutBuilder::Group<>(this, B_VERTICAL)
		.AddGroup(connectionOptionsLayout)
			.SetInsets(B_USE_ITEM_INSETS)
			.AddStrut(B_USE_ITEM_SPACING)
			.Add(fMaxConnections)
			.End()
		.AddGroup(zeroConfLayout)
			.SetInsets(B_USE_ITEM_INSETS)
			.AddGrid(B_USE_SMALL_SPACING, B_USE_SMALL_SPACING)
				.SetInsets(0, B_USE_ITEM_INSETS, 0, 0)
				.Add(fZeroConf, 0, 0)
				.AddTextControl(fServiceName, 0, 1, B_ALIGN_LEFT, 1, 2)
//		.AddGlue()
		.SetInsets(B_USE_WINDOW_SPACING, B_USE_WINDOW_SPACING,
			B_USE_WINDOW_SPACING, B_USE_DEFAULT_SPACING);
}

void
PoorManAdvancedView::SetMaxSimutaneousConnections(int32 num)
{
	if (num <= 0 || num > 200)
		fMaxConnections->SetValue(32);
	else
		fMaxConnections->SetValue(num);
}

void
PoorManAdvancedView::SetAdvertiseValue(bool state)
{
	if (state)
		fZeroConf->SetValue(B_CONTROL_ON);
	else
		fZeroConf->SetValue(B_CONTROL_OFF);
}
