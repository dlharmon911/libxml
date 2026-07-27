#include "internal/x_shared.h"

void xml_element_zero(xml_element_t* element)
{
	if (!element)
	{
		return;
	}

	element->m_name = NULL;
	element->m_attributes = NULL;
	element->m_children = NULL;
}

void xml_element_clear(xml_element_t* element)
{
	if (NULL == element)
	{
		return;
	}

	if (element->m_name)
	{
		al_ustr_free(element->m_name);
		element->m_name = NULL;
	}

	if (element->m_attributes)
	{
		size_t count = ogle_darray_size(element->m_attributes);

		for (size_t i = 0; i < count; ++i)
		{
			xml_attribute_t* attribute = (element->m_attributes + i);
			xml_attribute_clear(attribute);
		}

		ogle_darray_destroy(&element->m_attributes);
	}

	if (element->m_children)
	{
		size_t count = ogle_darray_size(element->m_children);
		for (size_t i = 0; i < count; ++i)
		{
			xml_child_t* child = (element->m_children + i);
			xml_child_clear(child);
		}

		ogle_darray_destroy(&element->m_children);
	}

	xml_element_zero(element);
}

xml_element_t* xml_element_create_empty()
{
	xml_element_t* element = (xml_element_t*)ogle_malloc(sizeof(xml_element_t));
	if (NULL == element)
	{
		return NULL;
	}

	xml_element_zero(element);

	return element;
}

static int32_t _xml_element_initialize(xml_element_t* element, o_stringview_t name)
{
	if (NULL == element)
	{
		return -1;
	}

	element->m_name = ogle_stringview_to_ustr(name);
	if (NULL == element->m_name)
	{
		return -1;
	}

	return 0;
}

xml_element_t* xml_element_create(o_stringview_t name)
{
	xml_element_t* element = (xml_element_t*)ogle_malloc(sizeof(xml_element_t));
	if (NULL == element)
	{
		return NULL;
	}

	xml_element_zero(element);

	if (!_xml_element_initialize(element, name))
	{
		xml_element_destroy(element);
		element = NULL;
	}

	return element;
}

void xml_element_destroy(xml_element_t* element)
{
	if (NULL == element)
	{
		return;
	}

	xml_element_clear(element);

	ogle_free(element);
}

bool xml_element_is_empty(const xml_element_t* element)
{
	if (NULL == element)
	{
		return true;
	}
	
	if (NULL == element->m_name && NULL == element->m_attributes && NULL == element->m_children)
	{
		return true;
	}

	return false;
}

bool xml_element_set_name(xml_element_t* element, o_stringview_t name)
{
	if (NULL == element)
	{
		return false;
	}

	if (element->m_name)
	{
		al_ustr_free(element->m_name);
		element->m_name = NULL;
	}

	element->m_name = ogle_stringview_to_ustr(name);

	if (NULL == element->m_name)
	{
		return false;
	}

	return true;
}

o_stringview_t xml_element_get_name(const xml_element_t* element)
{
	if (NULL == element || NULL == element->m_name)
	{
		return ogle_stringview_empty();
	}

	return ogle_stringview_from_ustr(element->m_name);
}

bool xml_element_has_attributes(const xml_element_t* element)
{
	if (NULL == element || NULL == element->m_attributes)
	{
		return false;
	}

	size_t count = ogle_darray_size(element->m_attributes);

	if (count > 0)
	{
		return true;
	}

	return false;
}

size_t xml_element_get_attribute_count(const xml_element_t* element)
{
	if (NULL == element || NULL == element->m_attributes)
	{
		return 0;
	}
	return ogle_darray_size(element->m_attributes);
}

xml_attribute_t* xml_element_get_attribute(const xml_element_t* element, size_t index)
{
	if (NULL == element || NULL == element->m_attributes)
	{
		return NULL;
	}
	
	size_t count = ogle_darray_size(element->m_attributes);
	
	if (index >= count)
	{
		return NULL;
	}

	return (element->m_attributes + index);
}

const xml_attribute_t* xml_element_get_attribute_const(const xml_element_t* element, size_t index)
{
	if (NULL == element || NULL == element->m_attributes)
	{
		return NULL;
	}

	size_t count = ogle_darray_size(element->m_attributes);

	if (index >= count)
	{
		return NULL;
	}

	return (element->m_attributes + index);
}

bool xml_element_add_attribute(xml_element_t* element, xml_attribute_t* attribute)
{
	if (NULL == element || NULL == attribute)
	{
		return false;
	}

	if (NULL == element->m_attributes)
	{
		element->m_attributes = ogle_darray_create(sizeof(xml_attribute_t));

		if (NULL == element->m_attributes)
		{
			return false;
		}
	}

	if (!ogle_darray_push_back(&element->m_attributes, attribute))
	{
		return false;
	}

	return true;
}

bool xml_element_has_children(const xml_element_t* element)
{
	if (NULL == element || NULL == element->m_children)
	{
		return false;
	}

	size_t count = ogle_darray_size(element->m_children);

	if (count > 0)
	{
		return true;
	}

	return false;
}

size_t xml_element_get_child_count(const xml_element_t* element)
{
	if (NULL == element || NULL == element->m_children)
	{
		return 0;
	}

	return ogle_darray_size(element->m_children);
}

xml_child_t* xml_element_get_child(const xml_element_t* element, size_t index)
{
	if (NULL == element || NULL == element->m_children)
	{
		return NULL;
	}

	size_t count = ogle_darray_size(element->m_children);

	if (index >= count)
	{
		return NULL;
	}

	return (element->m_children + index);
}

const xml_child_t* xml_element_get_child_const(const xml_element_t* element, size_t index)
{
	if (NULL == element || NULL == element->m_children)
	{
		return NULL;
	}

	size_t count = ogle_darray_size(element->m_children);

	if (index >= count)
	{
		return NULL;
	}

	return (element->m_children + index);
}

bool xml_element_add_child(xml_element_t* element, xml_child_t* child)
{
	if (NULL == element || NULL == child)
	{
		return false;
	}

	if (NULL == element->m_children)
	{
		element->m_children = (xml_child_t*)ogle_darray_create(sizeof(xml_child_t));
		if (NULL == element->m_children)
		{
			return false;
		}
	}

	if (!ogle_darray_push_back(&element->m_children, child))
	{
		return false;
	}

	return true;
}

bool xml_element_add_child_text(xml_element_t* element, o_stringview_t text)
{
	xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_text = NULL, .m_comment = NULL, .m_element = NULL };

	if (NULL == element || NULL == text.m_data || text.m_length == 0)
	{
		return false;
	}

	xml_child_zero(&child);

	child.m_type = XML_ELEMENT_CHILD_TYPE_TEXT;
	child.m_text = ogle_stringview_to_ustr(text);

	if (NULL == child.m_text)
	{
		return false;
	}

	return xml_element_add_child(element, &child);
}

bool xml_element_add_child_comment(xml_element_t* element, o_stringview_t comment)
{
	xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_text = NULL, .m_comment = NULL, .m_element = NULL };

	if (NULL == element || NULL == comment.m_data || comment.m_length == 0)
	{
		return false;
	}

	xml_child_zero(&child);

	child.m_type = XML_ELEMENT_CHILD_TYPE_COMMENT;
	child.m_comment = ogle_stringview_to_ustr(comment);

	if (NULL == child.m_comment)
	{
		return false;
	}

	return xml_element_add_child(element, &child);
}

bool xml_element_add_child_element(xml_element_t* element, const xml_element_t* child_element)
{
	xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_text = NULL, .m_comment = NULL, .m_element = NULL };

	if (NULL == element || NULL == child_element)
	{
		return false;
	}

	xml_child_zero(&child);

	child.m_type = XML_ELEMENT_CHILD_TYPE_ELEMENT;

	memcpy(&child.m_element, child_element, sizeof(xml_element_t));

	return xml_element_add_child(element, &child);
}
