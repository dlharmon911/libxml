#include "internal/x_shared.h"

void xml_child_zero(xml_child_t* child)
{
	if (NULL == child)
	{
		return;
	}

	child->m_type = XML_ELEMENT_CHILD_TYPE_INVALID;
	child->m_text = NULL;
}

void xml_child_clear(xml_child_t* child)
{
	if (NULL == child || XML_ELEMENT_CHILD_TYPE_INVALID == child->m_type || NULL == child->m_data)
	{
		return;
	}

	switch (child->m_type)
	{
	case XML_ELEMENT_CHILD_TYPE_COMMENT:
	{
		al_ustr_free(child->m_comment);
	} break;
	case XML_ELEMENT_CHILD_TYPE_ELEMENT:
	{
		xml_element_clear(&child->m_element);
	} break;
	case XML_ELEMENT_CHILD_TYPE_TEXT:
	{
		al_ustr_free(child->m_text);
	} break;
	default: break;
	}

	xml_child_zero(child);
}

xml_child_t* xml_child_create_empty()
{
	xml_child_t* child = (xml_child_t*)malloc(sizeof(xml_child_t));

	if (NULL == child)
	{
		return NULL;
	}

	xml_child_zero(child);

	return child;
}

static int32_t _xml_child_create_text(xml_child_t* child, o_stringview_t text)
{
	if (NULL == child || NULL == text.m_data || 0 == text.m_length)
	{
		return -1;
	}
	
	child->m_type = XML_ELEMENT_CHILD_TYPE_TEXT;
	child->m_text = ogle_stringview_to_ustr(text);
	
	if (NULL == child->m_text)
	{
		return -1;
	}

	return 0;
}

static int32_t _xml_child_create_comment(xml_child_t* child, o_stringview_t comment)
{
	if (NULL == child || NULL == comment.m_data || 0 == comment.m_length)
	{
		return -1;
	}

	child->m_type = XML_ELEMENT_CHILD_TYPE_COMMENT;
	child->m_comment = ogle_stringview_to_ustr(comment);

	if (NULL == child->m_comment)
	{
		return -1;
	}

	return 0;
}

static int32_t _xml_child_create_element(xml_child_t* child, const xml_element_t* element)
{
	if (NULL == child || NULL == element)
	{
		return -1;
	}
	child->m_type = XML_ELEMENT_CHILD_TYPE_ELEMENT;

	memcpy(&child->m_element, element, sizeof(xml_element_t));

	return 0;
}

xml_child_t* xml_child_create_text(o_stringview_t text)
{
	xml_child_t* child = (xml_child_t*)ogle_malloc(sizeof(xml_child_t));
	if (NULL == child)
	{
		return NULL;
	}

	xml_child_zero(child);

	if (_xml_child_create_text(child, text) < 0)
	{
		xml_child_destroy(child);
		child = NULL;
	}

	return child;
}

xml_child_t* xml_child_create_comment(o_stringview_t comment)
{
	xml_child_t* child = (xml_child_t*)ogle_malloc(sizeof(xml_child_t));
	if (NULL == child)
	{
		return NULL;
	}

	xml_child_zero(child);

	if (_xml_child_create_comment(child, comment) < 0)
	{
		xml_child_destroy(child);
		child = NULL;
	}

	return child;
}

xml_child_t* xml_child_create_element(const xml_element_t* element)
{
	xml_child_t* child = (xml_child_t*)ogle_malloc(sizeof(xml_child_t));
	if (NULL == child)
	{
		return NULL;
	}

	xml_child_zero(child);

	if (_xml_child_create_element(child, element) < 0)
	{
		xml_child_destroy(child);
		child = NULL;
	}

	return child;
}

void xml_child_destroy(xml_child_t* child)
{
	if (NULL == child)
	{
		return;
	}
	xml_child_clear(child);
	ogle_free(child);
}

bool xml_child_is_empty(const xml_child_t* child)
{
	if (NULL == child || XML_ELEMENT_CHILD_TYPE_INVALID == child->m_type || NULL == child->m_data)
	{
		return true;
	}

	return false;
}

int32_t xml_child_get_type(const xml_child_t* child)
{
	if (NULL == child)
	{
		return XML_ELEMENT_CHILD_TYPE_INVALID;
	}

	return child->m_type;
}

o_stringview_t xml_child_get_text(const xml_child_t* child)
{
	if (NULL == child || XML_ELEMENT_CHILD_TYPE_TEXT != child->m_type || NULL == child->m_text)
	{
		return ogle_stringview_empty();
	}
	
	return ogle_stringview_from_ustr(child->m_text);
}

o_stringview_t xml_child_get_comment(const xml_child_t* child)
{
	if (NULL == child || XML_ELEMENT_CHILD_TYPE_COMMENT != child->m_type || NULL == child->m_comment)
	{
		return ogle_stringview_empty();
	}

	return ogle_stringview_from_ustr(child->m_comment);
}

xml_element_t* xml_child_get_element(xml_child_t* child)
{
	if (NULL == child || XML_ELEMENT_CHILD_TYPE_ELEMENT != child->m_type)
	{
		return NULL;
	}

	return &child->m_element;
}

const xml_element_t* xml_child_get_element_const(const xml_child_t* child)
{
	if (NULL == child || XML_ELEMENT_CHILD_TYPE_ELEMENT != child->m_type)
	{
		return NULL;
	}

	return &child->m_element;
}
