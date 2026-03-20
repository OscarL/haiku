/*
 * Copyright 2020, Jérôme Duval, jerome.duval@gmail.com.
 * Distributed under the terms of the MIT license.
 */


#define DRIVER_NAME "wmi_gigabyte"
#define WMI_TRACE
#include "WMIPrivate.h"


#define ACPI_GIGABYTE_WMI_GUID		"DEADBEEF-2001-0000-00A0-C90629100000"
#define ACPI_GIGABYTE_WMI_INIT		'INIT'	// 0x54494E49 'TINI'
//#define ACPI_GIGABYTE_WMI_INIT		'INIT'	// 0x54494E49 'TINI'

#define TEMP_SENSORS_MAX	6


enum wmi_gigabyte_command {
	WMI_GB_QUERY_BUILD_DATE = 0x1,
	WMI_GB_QUERY_MBOARD_TYPE = 0x2,
	WMI_GB_QUERY_FW_VERSION = 0x4,
	WMI_GB_QUERY_MBOARD_NAME = 0x5,
	WMI_GB_QUERY_TEMPERATURE = 0x125
};


class WMIGigabyte {
public:
								WMIGigabyte(device_node* node);
								~WMIGigabyte();

			status_t			Temperature(uint32 sensor, uint32* data);
private:
			status_t 			_EvaluateMethod(uint32 method, uint32 arg0, uint32 arg1, uint32* value);

			device_node*		fNode;

			wmi_device_interface* wmi;
			wmi_device			wmi_cookie;
};



WMIGigabyte::WMIGigabyte(device_node* node)
	:
	fNode(node)	// unused
{
	CALLED();

	device_node* parent;
	parent = gDeviceManager->get_parent_node(node);
	gDeviceManager->get_driver(parent, (driver_module_info**)&wmi, (void**)&wmi_cookie);
	gDeviceManager->put_node(parent);

	const char* uid = wmi->get_uid(wmi_cookie);

	TRACE("WMIGigabyte using _UID %s\n", uid);

//	uint32 value;
//	if (_EvaluateMethod(ASUS_WMI_METHODID_INIT, 0, 0, &value) == B_OK)
//		TRACE("_INIT: %x\n", value);

	// example of calling SMBios;
	// bool foo = gSMBios->match_vendor_product("ASUSTeK COMPUTER INC.", "UX430UAR");
}


WMIGigabyte::~WMIGigabyte()
{
}


status_t
WMIGigabyte::_EvaluateMethod(uint32 methodId, uint32 arg0, uint32 arg1, uint32* returnValue)
{
	CALLED();

	uint32 params[] = { arg0, arg1, 0, 0, 0 };
	acpi_data inBuffer = { sizeof(params), params };
	acpi_data outBuffer = { ACPI_ALLOCATE_BUFFER, NULL };

	status_t status = wmi->evaluate_method(wmi_cookie, 0, methodId, &inBuffer, &outBuffer);
	if (status != B_OK)
		return status;

	acpi_object_type* object = (acpi_object_type*)outBuffer.pointer;
	uint32 result = 0;
	if (object != NULL) {
		if (object->object_type == ACPI_TYPE_INTEGER)
			result = object->integer.integer;
		free(object);
	}

	if (returnValue != NULL)
		*returnValue = result;

	return B_OK;
}


status_t
WMIGigabyte::Temperature(uint32 sensor, uint32* value)
{
	status_t result = _EvaluateMethod(WMI_GB_QUERY_TEMPERATURE, sensor, 0, value);

	TRACE("Gigabyte WMI Temperature: _EvaluateMethod() returned: %x\n", result);
	if (result == B_OK)
		TRACE_ALWAYS("Gigabyte WMI Temperature for sensor %d: %d\n", sensor, *value);
	return result;
}



//	#pragma mark - driver module API


static float
wmi_gb_support(device_node* parent)
{
	// Make sure parent is really a wmi device.
	const char* bus;
	if (gDeviceManager->get_attr_string(parent, B_DEVICE_BUS, &bus, false))
		return -1;

	if (strcmp(bus, "wmi"))
		return 0.0;

	// Check whether it's a Gigabyte WMI Temperature device.
	const char* guid;
	if (gDeviceManager->get_attr_string(parent, WMI_GUID_STRING_ITEM, &guid, false) != B_OK
		|| strcmp(guid, ACPI_GIGABYTE_WMI_GUID) != 0) {
		TRACE("wmi_gb_support: unknown guid = '%s'\n", guid);
		return 0.0;
	}

	TRACE_ALWAYS("found a Gigabyte wmi temperature device. GUID: %s\n", guid);
	return 0.6;
}


static status_t
wmi_gb_register_device(device_node* node)
{
	CALLED();
	device_attr attrs[] = {
		{ B_DEVICE_PRETTY_NAME, B_STRING_TYPE, { .string = "Gigabyte WMI Temperature Device" }},
		{ NULL }
	};

	return gDeviceManager->register_node(node, WMI_GIGABYTE_DRIVER_NAME, attrs, NULL, NULL);
}


static status_t
wmi_gb_init_driver(device_node* node, void** driverCookie)
{
	CALLED();

	WMIGigabyte* device = new(std::nothrow) WMIGigabyte(node);
	if (device == NULL)
		return B_NO_MEMORY;

#if 1	// Just for testing / logging.
	uint32 dummy;
	for (int i = 0; i < TEMP_SENSORS_MAX; i++)
		device->Temperature(i, &dummy);
#def

	*driverCookie = device;
	return B_OK;
}


static void
wmi_gb_uninit_driver(void* driverCookie)
{
	CALLED();
	WMIGigabyte* device = (WMIGigabyte*)driverCookie;
	delete device;
}


static status_t
wmi_gb_register_child_devices(void* cookie)
{
	CALLED();
	// Should I publish here a "/dev/hwmon/wmi_gigabyte" device?
	return B_OK;
}


driver_module_info gWMIGigabyteDriverModule = {
	{
		WMI_GIGABYTE_DRIVER_NAME,
		0,
		NULL
	},

	wmi_gb_support,
	wmi_gb_register_device,
	wmi_gb_init_driver,
	wmi_gb_uninit_driver,
	wmi_gb_register_child_devices,
	NULL,	// rescan
	NULL,	// removed
};
