#include "internal/x_shared.h"

void xml_attribute_zero(xml_attribute_t* attribute)
{
	if (!attribute)
	{
		return;
	}

	attribute->m_name = NULL;
	attribute->m_value = NULL;
}

void xml_attribute_clear(xml_attribute_t* attribute)
{
	if (!attribute)
	{
		return;
	}

	if (attribute->m_name)
	{
		al_ustr_free(attribute->m_name);
	}

	if (attribute->m_value)
	{
		al_ustr_free(attribute->m_value);
	}

	xml_attribute_zero(attribute);
}

xml_attribute_t* xml_attribute_create_empty()
{
	xml_attribute_t* attribute = (xml_attribute_t*)ogle_malloc(sizeof(xml_attribute_t));

	if (!attribute)
	{
		return NULL;
	}

	xml_attribute_zero(attribute);

	return attribute;
}

static int32_t _xml_attribute_initialize(xml_attribute_t* attribute, o_stringview_t name, o_stringview_t value)
{
	if (NULL == attribute)
	{
		return -1;
	}

	attribute->m_name = ogle_stringview_to_ustr(name);
	if (NULL == attribute->m_name)
	{
		return -1;
	}

	attribute->m_value = ogle_stringview_to_ustr(value);
	if (NULL == attribute->m_value)
	{
		return -1;
	}

	return 0;
}

xml_attribute_t* xml_attribute_create(o_stringview_t name, o_stringview_t value)
{
	xml_attribute_t* attribute = (xml_attribute_t*)ogle_malloc(sizeof(xml_attribute_t));

	if (!attribute)
	{
		return NULL;
	}

	xml_attribute_zero(attribute);

	if (!_xml_attribute_initialize(attribute, name, value))
	{
		xml_attribute_destroy(attribute);
		attribute = NULL;
	}

	return attribute;
}

void xml_attribute_destroy(xml_attribute_t* attribute)
{
	if (NULL == attribute)
	{
		return;
	}

	xml_attribute_clear(attribute);

	ogle_free(attribute);
}

bool xml_attribute_is_empty(const xml_attribute_t* attribute)
{
	if (NULL == attribute)
	{
		return true;
	}

	if (NULL == attribute->m_name && NULL == attribute->m_value)
	{
		return true;
	}

	return false;
}

bool xml_attribute_set_name(xml_attribute_t* attribute, o_stringview_t name)
{
	if (NULL == attribute)
	{
		return false;
	}

	if (attribute->m_name)
	{
		al_ustr_free(attribute->m_name);
		attribute->m_name = NULL;
	}

	attribute->m_name = ogle_stringview_to_ustr(name);
	
	if (!attribute->m_name)
	{
		return false;
	}	

	return true;
}

bool xml_attribute_set_value(xml_attribute_t* attribute, o_stringview_t value)
{
	if (NULL == attribute)
	{
		return false;
	}

	if (attribute->m_value)
	{
		al_ustr_free(attribute->m_value);
		attribute->m_value = NULL;
	}

	attribute->m_value = ogle_stringview_to_ustr(value);

	if (!attribute->m_value)
	{
		return false;
	}

	return true;
}

o_stringview_t xml_attribute_get_name(const xml_attribute_t* attribute)
{
	if (NULL == attribute)
	{
		return ogle_stringview_empty();
	}

	return ogle_stringview_from_ustr(attribute->m_name);
}

o_stringview_t xml_attribute_get_value(const xml_attribute_t* attribute)
{
	if (NULL == attribute)
	{
		return ogle_stringview_empty();
	}

	return ogle_stringview_from_ustr(attribute->m_value);
}
