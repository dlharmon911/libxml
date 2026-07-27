#include "internal/x_shared.h"

bool xml_is_name_start_char(int32_t c)
{
	if (c == ':' || (c >= 'A' && c <= 'Z') || c == '_' || (c >= 'a' && c <= 'z'))
	{
		return true;
	}

	return false;
}

bool xml_is_name_char(int32_t c)
{
	if (xml_is_name_start_char(c) || c == '-' || c == '.' || (c >= '0' && c <= '9') || c == 0xB7)
	{
		return true;
	}

	return false;
}

bool xml_is_whitespace(int32_t c)
{
	if (c == 0x20 || c == 0x9 || c == 0xD || c == 0xA)
	{
		return true;
	}
	return false;
}
