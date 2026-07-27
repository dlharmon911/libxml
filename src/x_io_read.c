#include "internal/x_shared.h"

typedef struct xml_parse_data_tag_t
{
	o_stringview_t m_view;
	xml_document_t* m_document;
} xml_parse_data_t;

static int32_t xml_document_parse_quoted_value(xml_parse_data_t* data, ALLEGRO_USTR* value)
{
	int32_t quote_char = data->m_view.m_data[0];

	data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);

	if (data->m_view.m_length == 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_quoted_value: unexpected end of input while parsing quoted value");
		return -1;
	}
	
	while (data->m_view.m_data[0] != quote_char)
	{
		al_ustr_append_chr(value, data->m_view.m_data[0]);

		data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);

		if (data->m_view.m_length == 0)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_quoted_value: unexpected end of input while parsing quoted value");
			return -1;
		}
	}

	data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);
	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

	if (data->m_view.m_length == 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_quoted_value: unexpected end of input after parsing quoted value");
		return -1;
	}

	return 0;
}

static int32_t xml_document_parse_identifier(xml_parse_data_t* data, ALLEGRO_USTR** name)
{
	if (NULL == data)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_identifier: data is NULL");
		return -1;
	}

	if (NULL == name)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_identifier: name is NULL");
		return -1;
	}

	*name = al_ustr_dup(al_ustr_empty_string());
	if (NULL == *name)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_identifier: failed to allocate memory for name");
		return -1;
	}

	al_ustr_append_chr(*name, data->m_view.m_data[0]);

	data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);

	if (data->m_view.m_length == 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_identifier: unexpected end of input");
		return -1;
	}

	while (xml_is_name_char(data->m_view.m_data[0]))
	{
		al_ustr_append_chr(*name, data->m_view.m_data[0]);

		data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);

		if (data->m_view.m_length == 0)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_identifier: unexpected end of input while parsing identifier");
			return -1;
		}
	}

	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

	if (data->m_view.m_length == 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_identifier: unexpected end of input after identifier: %s", al_cstr(*name));
		return -1;
	}

	return 0;
}

static int32_t xml_document_parse_attribute_list(xml_parse_data_t* data, xml_element_t* element)
{
	if (NULL == data || NULL == data->m_document || ogle_stringview_is_empty(data->m_view))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: invalid parameters");
		return -1;
	}

	while (data->m_view.m_length > 0 && xml_is_name_start_char(data->m_view.m_data[0]))
	{
		xml_attribute_t attribute = { .m_name = NULL, .m_value = NULL };

		attribute.m_value = al_ustr_dup(al_ustr_empty_string());
		if (NULL == attribute.m_value)
		{
			xml_attribute_clear(&attribute);
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to allocate memory for attribute value");
			return -1;
		}

		if (0 != xml_document_parse_identifier(data, &attribute.m_name))
		{
			xml_attribute_clear(&attribute);
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to parse attribute name");
			return -1;
		}

		if (data->m_view.m_length == 0 || data->m_view.m_data[0] != '=')
		{
			xml_attribute_clear(&attribute);
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: expected '=' after attribute name");
			return -1;
		}

		data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);
		data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

		if (data->m_view.m_length == 0 || (data->m_view.m_data[0] != '"' && data->m_view.m_data[0] != '\''))
		{
			xml_attribute_clear(&attribute);
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: expected '\"' or '\\'' after '='");
			return -1;
		}

		if (0 != xml_document_parse_quoted_value(data, attribute.m_value))
		{
			xml_attribute_clear(&attribute);
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to parse attribute value");
			return -1;
		}

		size_t count = ogle_darray_size(element->m_attributes);
		for (size_t i = 0; i < count; ++i)
		{
			const xml_attribute_t* existing_attribute = (element->m_attributes + i);
			if (al_ustr_equal(existing_attribute->m_name, attribute.m_name))
			{
				xml_attribute_clear(&attribute);
				ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: duplicate attribute name: %s", al_cstr(attribute.m_name));
				return -1;
			}
		}

		if (!xml_element_add_attribute(element, &attribute))
		{
			xml_attribute_clear(&attribute);
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to add attribute to element");
			return -1;
		}
	}

	return 0;
}

static int32_t xml_document_parse_header(xml_parse_data_t* data)
{
	xml_element_t temp_element = { .m_name = NULL, .m_attributes = NULL, .m_children = NULL };

	if (NULL == data || NULL == data->m_document || ogle_stringview_is_empty(data->m_view))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: invalid parameters");
		return -1;
	}

	if (0 != xml_document_parse_attribute_list(data, &temp_element))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_header: failed to parse header element");
		return -1;
	}

	if (data->m_view.m_length == 0 || !ogle_stringview_starts_with(data->m_view, XML_HEADER_END_TAG))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_header: expected '?>' at the end of header element");
		return -1;
	}

	data->m_view = ogle_stringview_ltrim_count(data->m_view, XML_HEADER_END_TAG.m_length);
	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

	if (data->m_view.m_length == 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_header: unexpected end of input after header element");
		return -1;
	}

	size_t count = ogle_darray_size(temp_element.m_attributes);
	for (size_t i = 0; i < count; ++i)
	{
		xml_attribute_t* attribute = (temp_element.m_attributes + i);

		if (NULL == attribute)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_header: invalid attribute in header element");
			return -1;
		}

		if (NULL == attribute->m_name || NULL == attribute->m_value)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_header: invalid attribute in header element");
			return -1;
		}

		o_stringview_t name_view = ogle_stringview_from_ustr(attribute->m_name);

		if (ogle_stringview_equals(name_view, XML_DOCUMENT_VERSION_NAME_STRING))
		{
			data->m_document->m_version = attribute->m_value;
			attribute->m_value = NULL;
		}
		else if (ogle_stringview_equals(name_view, XML_DOCUMENT_ENCODING_NAME_STRING))
		{
			data->m_document->m_encoding = attribute->m_value;
			attribute->m_value = NULL;
		}
		xml_attribute_clear(attribute);
	}

	ogle_darray_destroy(&temp_element.m_attributes);
	temp_element.m_attributes = NULL;

	if (NULL == data->m_document->m_version)
	{
		data->m_document->m_version = ogle_stringview_to_ustr(XML_DOCUMENT_DEFAULT_VERSION_VALUE_STRING);
	}

	if (NULL == data->m_document->m_encoding)
	{
		data->m_document->m_encoding = ogle_stringview_to_ustr(XML_DOCUMENT_DEFAULT_ENCODING_VALUE_STRING);
	}

	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

	return 0;
}

static int32_t xml_document_parse_comment(xml_parse_data_t* data, ALLEGRO_USTR** comment)
{
	if (NULL == data || NULL == data->m_document || ogle_stringview_is_empty(data->m_view) || NULL == comment)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_comment: invalid parameters");
		return -1;
	}

	*comment = al_ustr_dup(al_ustr_empty_string());
	if (NULL == *comment)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_comment: failed to allocate memory for comment");
		return -1;
	}

	data->m_view = ogle_stringview_ltrim_count(data->m_view, XML_COMMENT_START_TAG.m_length);

	while (!ogle_stringview_starts_with(data->m_view, XML_COMMENT_END_TAG))
	{
		if (data->m_view.m_length == 0)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_comment: unexpected end of input while parsing comment");
			al_ustr_free(*comment);
			*comment = NULL;
			return -1;
		}
		al_ustr_append_chr(*comment, data->m_view.m_data[0]);
		data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);
	}

	data->m_view = ogle_stringview_ltrim_count(data->m_view, XML_COMMENT_END_TAG.m_length);
	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

	return 0;
}

int32_t xml_document_parse_child(xml_parse_data_t* data, xml_child_t* child);

static int32_t xml_document_parse_element(xml_parse_data_t* data, xml_element_t* element)
{
	data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);
	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);
	if (0 != xml_document_parse_identifier(data, &element->m_name))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: failed to parse element name");
		return -1;
	}

	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);
	if (0 != xml_document_parse_attribute_list(data, element))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: failed to parse element attributes");
		return -1;
	}

	if (0 != xml_document_parse_attribute_list(data, element))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_header: failed to parse header element");
		return -1;
	}

	if (ogle_stringview_starts_with(data->m_view, XML_ELEMENT_SELF_CLOSING_TAG))
	{
		data->m_view = ogle_stringview_ltrim_count(data->m_view, XML_ELEMENT_SELF_CLOSING_TAG.m_length);
		data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);
		return 0;
	}

	if ('>' != data->m_view.m_data[0])
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: expected '>' after element name");
		return -1;
	}
	data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);
	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);
	if (0 == data->m_view.m_length)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: failed to parse element children");
		return -1;
	}

	while (!ogle_stringview_starts_with(data->m_view, XML_ELEMENT_END_TAG))
	{
		if (0 == data->m_view.m_length)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: failed to parse element children");
			return -1;
		}

		xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_element = NULL };

		if (0 != xml_document_parse_child(data, &child))
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to parse root element");
			return -1;
		}

		if (NULL == element->m_children)
		{
			element->m_children = (xml_child_t*)ogle_darray_create(sizeof(xml_child_t));
			if (NULL == element->m_children)
			{
				ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to allocate memory for document children");
				return -1;
			}
		}

		if (!ogle_darray_push_back(&element->m_children, &child))
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to add child to document");
			return -1;
		}

		data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);
	}

	data->m_view = ogle_stringview_ltrim_count(data->m_view, XML_ELEMENT_END_TAG.m_length);
	if (0 == data->m_view.m_length)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: failed to parse element children");
		return -1;
	}

	ALLEGRO_USTR* temp = NULL;
	if (0 != xml_document_parse_identifier(data, &temp))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: failed to parse element end tag");
		return -1;
	}

	if (al_ustr_compare(element->m_name, temp) != 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: element end tag does not match start tag");
		al_ustr_free(temp);
		return -1;
	}

	al_ustr_free(temp);

	if (0 == data->m_view.m_length)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: failed to parse element children");
		return -1;
	}

	if ('>' != data->m_view.m_data[0])
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_element: expected '>' after element name");
		return -1;
	}

	data->m_view = ogle_stringview_ltrim_count(data->m_view, 1);
	data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

	return 0;
}

int32_t xml_document_parse_child(xml_parse_data_t* data, xml_child_t* child)
{
	int32_t result = 0;

	if (NULL == data || NULL == data->m_document || ogle_stringview_is_empty(data->m_view))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_child: invalid parameters");
		return -1;
	}

	o_stringview_t temp_view = ogle_stringview_ltrim_whitespace(data->m_view);
	if ('<' != temp_view.m_data[0])
	{
		child->m_type = XML_ELEMENT_CHILD_TYPE_TEXT;
		child->m_text = al_ustr_dup(al_ustr_empty_string());
		
		if (NULL == child->m_text)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_child: failed to allocate memory for text child");
			return -1;
		}

		while ('<' != temp_view.m_data[0])
		{
			if (temp_view.m_length == 0)
			{
				ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_child: unexpected end of input while parsing text child");
				al_ustr_free(child->m_text);
				child->m_text = NULL;
				return -1;
			}
			al_ustr_append_chr(child->m_text, temp_view.m_data[0]);
			temp_view = ogle_stringview_ltrim_count(temp_view, 1);
		}

		data->m_view = ogle_stringview_ltrim_count(data->m_view, al_ustr_size(child->m_text));

		return 0;
	}

	data->m_view = temp_view;
	if (0 == data->m_view.m_length)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_child: unexpected end of input after '<'");
		return -1;
	}

	if (ogle_stringview_starts_with(data->m_view, XML_COMMENT_START_TAG))
	{
		child->m_type = XML_ELEMENT_CHILD_TYPE_COMMENT;
		result = xml_document_parse_comment(data, &child->m_comment);
	}
	else
	{
		child->m_type = XML_ELEMENT_CHILD_TYPE_ELEMENT;
		result = xml_document_parse_element(data, &child->m_element);
	}

	if (0 != result)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_child: failed to parse child");
		child->m_type = XML_ELEMENT_CHILD_TYPE_INVALID;
		return -1;
	}

	return result;
}


static int32_t xml_document_parse_data(xml_parse_data_t* data)
{
	if (NULL == data || NULL == data->m_document || ogle_stringview_is_empty(data->m_view))
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: invalid parameters");
		return -1;
	}

	if (data->m_view.m_data[0] != '<')
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: document does not start with '<'");
		return -1;
	}

	if (ogle_stringview_starts_with(data->m_view, XML_HEADER_START_TAG))
	{
		data->m_view = ogle_stringview_ltrim_count(data->m_view, XML_HEADER_START_TAG.m_length);
		data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);

		if (0 != xml_document_parse_header(data))
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to parse document header");
			return -1;
		}

		if (data->m_view.m_length == 0)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: unexpected end of input after parsing header element");
			return -1;
		}
	}

	bool root_element_parsed = false;

	while (data->m_view.m_length > 0)
	{
		xml_child_t child = { .m_type = XML_ELEMENT_CHILD_TYPE_INVALID, .m_element = NULL };

		if (0 != xml_document_parse_child(data, &child))
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to parse root element");
			xml_child_clear(&child);
			return -1;
		}

		if (child.m_type == XML_ELEMENT_CHILD_TYPE_ELEMENT)
		{
			if (root_element_parsed)
			{
				ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: multiple root elements found");
				xml_child_clear(&child);
				return -1;
			}

			root_element_parsed = true;
		}

		if (child.m_type == XML_ELEMENT_CHILD_TYPE_TEXT)
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: unexpected text node found outside of root element");
			xml_child_clear(&child);
			return -1;
		}

		if (NULL == data->m_document->m_children)
		{
			data->m_document->m_children = (xml_child_t*)ogle_darray_create(sizeof(xml_child_t));
			if (NULL == data->m_document->m_children)
			{
				ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to allocate memory for document children");
				xml_child_clear(&child);
				return -1;
			}
		}

		if (!ogle_darray_push_back(&data->m_document->m_children, &child))
		{
			ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_parse_data: failed to add child to document");
			return -1;
		}

		data->m_view = ogle_stringview_ltrim_whitespace(data->m_view);
	}

	size_t child_count = ogle_darray_size(data->m_document->m_children);
	for (size_t i = 0; i < child_count; ++i)
	{
		xml_child_t* child = (data->m_document->m_children + i);

		int p = 0;
	}

	return 0;
}

static int32_t xml_document_parse_file(ALLEGRO_FILE* file, xml_document_t* document)
{
	o_memchunk_t chunk = { .m_data = NULL, .m_length = 0 };
	xml_parse_data_t data = { .m_view = {.m_data = NULL, .m_length = 0 }, .m_document = NULL };
	int32_t result = 0;

	if (NULL == file)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: file is NULL");
		return -1;
	}

	if (NULL == document)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: document is NULL");
		return -1;
	}

	if (ogle_memchunk_load(file, &chunk) != 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: failed to load file into memory");
		return -1;
	}

	data.m_view.m_data = (const char*)chunk.m_data;
	data.m_view.m_length = chunk.m_length;
	data.m_document = document;

	result = xml_document_parse_data(&data);

	ogle_memchunk_clean(&chunk);

	return result;
}

int32_t xml_document_read_from_file(ALLEGRO_FILE* file, xml_document_t** document)
{
	if (NULL == file)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: file is NULL");
		return -1;
	}

	if (NULL == document)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: document is NULL");
		return -1;
	}

	*document = (xml_document_t*)ogle_malloc(sizeof(xml_document_t));

	if (!*document)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: failed to create document");
		return -1;
	}

	xml_document_zero(*document);

	if (xml_document_parse_file(file, *document) != 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: failed to parse document");
		xml_document_destroy(*document);
		*document = NULL;
		return -1;
	}

	return 0;
}

int32_t xml_document_load_from_file(const char* filename, xml_document_t** document)
{
	ALLEGRO_FILE* file = NULL;
	int32_t result = 0;

	if (NULL == filename)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: filename is NULL");
		return -1;
	}

	file = al_fopen(filename, "rb");

	if (NULL == file)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_parse_document: failed to open file");
		return -1;
	}

	result = xml_document_read_from_file(file, document);

	al_fclose(file);

	return result;
}
