/* PoorManAdvancedView.h
 *
 *	Philip Harrison
 *	Started: 5/12/2004
 *	Version: 0.1
 */
 
#ifndef POOR_MAN_ADVANCED_VIEW_H
#define POOR_MAN_ADVANCED_VIEW_H

#include <CheckBox.h>
#include <TextControl.h>
#include <View.h>

#include "StatusSlider.h"


class PoorManAdvancedView: public BView {
public:
							PoorManAdvancedView(const char *name);

			int32			MaxSimultaneousConnections()
								{ return fMaxConnections->Value(); }
			void			SetMaxSimutaneousConnections(int32 num);

			bool			AdvertiseValue() { return fZeroConf->Value() == B_CONTROL_ON; }
			void			SetAdvertiseValue(bool state);

	const	char* 			ServiceName() const { return fServiceName->Text(); }
			void			SetServiceName(const char* name) { fServiceName->SetText(name); }
private:
			// Advanced Tab
			// Connections Options
			StatusSlider*	fMaxConnections;
			BTextControl*	fServiceName;
			BCheckBox*		fZeroConf;
};

#endif
