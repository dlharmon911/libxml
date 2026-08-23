#include "internal/x_shared.h"

void xml_document_zero(xml_document_t* document)
{
	if (!document)
	{
		return;
	}

	document->m_children = NULL;
	document->m_version = NULL;
	document->m_encoding = NULL;
}

void xml_document_clear(xml_document_t* document)
{
	if (NULL == document)
	{
		return;
	}

	if (document->m_children)
	{
		size_t count = ogle_darray_size(document->m_children);
		for (size_t i = 0; i < count; ++i)
		{
			xml_child_t* child = (document->m_children + i);
			xml_child_clear(child);
		}

		ogle_darray_destroy(&document->m_children);
	}

	if (document->m_version)
	{
		al_ustr_free(document->m_version);
	}

	if (document->m_encoding)
	{
		al_ustr_free(document->m_encoding);
	}

	xml_document_zero(document);
}

xml_document_t* xml_document_create_empty()
{
	xml_document_t* document = (xml_document_t*)al_malloc(sizeof(xml_document_t));
	if (!document)
	{
		return NULL;
	}

	xml_document_zero(document);

	return document;
}

static int32_t _xml_document_initialize(xml_document_t* document, o_stringview_t version, o_stringview_t encoding)
{
	if (!document)
	{
		return -1;
	}

	if (!ogle_stringview_is_empty(version))
	{
		document->m_version = ogle_stringview_to_ustr(version);
		if (!document->m_version)
		{
			return -1;
		}
	}

	if (!ogle_stringview_is_empty(encoding))
	{
		document->m_encoding = ogle_stringview_to_ustr(encoding);
		if (!document->m_encoding)
		{
			return -1;
		}
	}

	return 0;
}

xml_document_t* xml_document_create(o_stringview_t version, o_stringview_t encoding)
{
	xml_document_t* document = xml_document_create_empty();

	if (!document)
	{
		return NULL;
	}

	if (_xml_document_initialize(document, version, encoding) != 0)
	{
		xml_document_destroy(document);
		document = NULL;
	}

	return document;
}

void xml_document_destroy(xml_document_t* document)
{
	if (NULL == document)
	{
		return;
	}
	xml_document_clear(document);
	ogle_free(document);
}

bool xml_document_is_empty(const xml_document_t* document)
{
	if (NULL == document)
	{
		return true;
	}

	return (NULL == document->m_children) && (NULL == document->m_version) && (NULL == document->m_encoding);
}

bool xml_document_set_version(xml_document_t* document, o_stringview_t version)
{
	if (NULL == document)
	{
		return false;
	}

	if (document->m_version)
	{
		al_ustr_free(document->m_version);
		document->m_version = NULL;
	}

	document->m_version = ogle_stringview_to_ustr(version);
	if (NULL == document->m_version)
	{
		return false;
	}

	return true;
}

o_stringview_t xml_document_get_version(const xml_document_t* document)
{
	if (NULL == document || NULL == document->m_version)
	{
		return ogle_stringview_empty();
	}
	return ogle_stringview_from_ustr(document->m_version);
}

bool xml_document_set_encoding(xml_document_t* document, o_stringview_t encoding)
{
	if (NULL == document)
	{
		return false;
	}

	if (document->m_encoding)
	{
		al_ustr_free(document->m_encoding);
		document->m_encoding = NULL;
	}

	document->m_encoding = ogle_stringview_to_ustr(encoding);

	if (NULL == document->m_encoding)
	{
		return false;
	}

	return true;
}

o_stringview_t xml_document_get_encoding(const xml_document_t* document)
{
	if (NULL == document || NULL == document->m_encoding)
	{
		return ogle_stringview_empty();
	}

	return ogle_stringview_from_ustr(document->m_encoding);
}

bool xml_document_has_children(const xml_document_t* document)
{
	if (NULL == document || NULL == document->m_children)
	{
		return false;
	}

	return ogle_darray_size(document->m_children) > 0;
}

size_t xml_document_get_child_count(const xml_document_t* document)
{
	if (NULL == document || NULL == document->m_children)
	{
		return 0;
	}

	return ogle_darray_size(document->m_children);
}

xml_child_t* xml_document_get_child(const xml_document_t* document, size_t index)
{
	if (NULL == document || NULL == document->m_children)
	{
		return NULL;
	}

	size_t count = ogle_darray_size(document->m_children);

	if (index >= count)
	{
		return NULL;
	}
	
	return (document->m_children + index);
}

const xml_child_t* xml_document_get_child_const(const xml_document_t* document, size_t index)
{
	if (NULL == document || NULL == document->m_children)
	{
		return NULL;
	}

	size_t count = ogle_darray_size(document->m_children);

	if (index >= count)
	{
		return NULL;
	}

	return (document->m_children + index);
}

xml_element_t* xml_document_get_root_element(xml_document_t* document)
{
	if (NULL == document || NULL == document->m_children)
	{
		return NULL;
	}
	
	size_t count = ogle_darray_size(document->m_children);
	
	for (size_t i = 0; i < count; ++i)
	{
		xml_child_t* child = (document->m_children + i);
		if (child && child->m_type == XML_ELEMENT_CHILD_TYPE_ELEMENT)
		{
			return &child->m_element;
		}
	}

	return NULL;
}

const xml_element_t* xml_document_get_root_element_const(const xml_document_t* document)
{
	if (NULL == document || NULL == document->m_children)
	{
		return NULL;
	}

	size_t count = ogle_darray_size(document->m_children);

	for (size_t i = 0; i < count; ++i)
	{
		const xml_child_t* child = (document->m_children + i);
		if (child && child->m_type == XML_ELEMENT_CHILD_TYPE_ELEMENT)
		{
			return &child->m_element;
		}
	}

	return NULL;
}


bool xml_document_add_child(xml_document_t* document, const xml_child_t* child)
{
	if (NULL == document || NULL == child)
	{
		return false;
	}
	
	if (NULL == document->m_children)
	{
		document->m_children = ogle_darray_create(sizeof(xml_child_t));
		if (NULL == document->m_children)
		{
			return false;
		}
	}

	if (!ogle_darray_push_back(&document->m_children, child))
	{
		return false;
	}

	return true;
}

bool xml_document_add_child_text(xml_document_t* document, o_stringview_t text)
{
	xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_data = NULL };

	if (NULL == document)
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

	if (!xml_document_add_child(document, &child))
	{
		al_ustr_free(child.m_text);
		return false;
	}

	return true;
}

bool xml_document_add_child_comment(xml_document_t* document, o_stringview_t comment)
{
	xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_data = NULL };

	if (NULL == document)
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

	if (!xml_document_add_child(document, &child))
	{
		al_ustr_free(child.m_comment);
		return false;
	}

	return true;
}

bool xml_document_add_child_element(xml_document_t* document, const xml_element_t* child_element)
{
	if (NULL == document || NULL == child_element)
	{
		return false;
	}
	
	xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_data = NULL };
	
	xml_child_zero(&child);

	child.m_type = XML_ELEMENT_CHILD_TYPE_ELEMENT;

	memcpy(&child.m_element, child_element, sizeof(xml_element_t));
	
	if (!xml_document_add_child(document, &child))
	{
		xml_element_clear(&child.m_element);
		return false;
	}

	return true;
}
