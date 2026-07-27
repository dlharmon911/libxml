#include "internal/x_shared.h"

static int32_t g_indent_level = 0;

int32_t xml_document_write_attribute(ALLEGRO_FILE* file, const xml_attribute_t* attribute);
int32_t xml_document_write_attribute_list(ALLEGRO_FILE* file, const xml_attribute_t* attribute, size_t n);
int32_t xml_document_write_element(ALLEGRO_FILE* file, const xml_element_t* element);
int32_t xml_document_write_comment(ALLEGRO_FILE* file, const ALLEGRO_USTR* comment);
int32_t xml_document_write_child(ALLEGRO_FILE* file, const xml_child_t* child);
int32_t xml_document_write_children(ALLEGRO_FILE* file, const xml_child_t* children, size_t n);
int32_t xml_document_write_header(ALLEGRO_FILE* file, const xml_document_t* document);

static int32_t file_write_char(ALLEGRO_FILE* file, int32_t c)
{
	if (al_fputc(file, c) == EOF)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "file_write_char: failed to write character to file");
		return -1;
	}

	return 0;
}

static int32_t file_write_stringview(ALLEGRO_FILE* file, o_stringview_t view)
{
	if (al_fwrite(file, view.m_data, view.m_length) != view.m_length)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "file_write_stringview: failed to write stringview to file");
		return -1;
	}
	return 0;
}

static int32_t file_write_indent(ALLEGRO_FILE* file)
{
	for (int32_t i = 0; i < g_indent_level; ++i)
	{
		if (file_write_char(file, '\t') != 0)
		{
			return -1;
		}
	}

	return 0;
}

static int32_t file_write_ustr(ALLEGRO_FILE* file, const ALLEGRO_USTR* name)
{
	size_t length = al_ustr_length(name);
	for (size_t i = 0; i < length; ++i)
	{
		int32_t c = al_ustr_get(name, (int32_t)i);

		if (file_write_char(file, c) != 0)
		{
			return -1;
		}
	}

	return 0;
}

static int32_t file_write_quoted_value(ALLEGRO_FILE* file, const ALLEGRO_USTR* value)
{
	if (file_write_char(file, '\"') != 0)
	{
		return -1;
	}

	if (file_write_ustr(file, value) != 0)
	{
		return -1;
	}

	if (file_write_char(file, '\"') != 0)
	{
		return -1;
	}

	return 0;
}

int32_t xml_document_write_attribute(ALLEGRO_FILE* file, const xml_attribute_t* attribute)
{
	if (0 != file_write_ustr(file, attribute->m_name))
	{
		return -1;
	}

	if (file_write_char(file, '=') != 0)
	{
		return -1;
	}

	if (0 != file_write_quoted_value(file, attribute->m_value))
	{
		return -1;
	}

	return 0;
}

int32_t xml_document_write_attribute_list(ALLEGRO_FILE* file, const xml_attribute_t* attribute, size_t n)
{
	for (size_t i = 0; i < n; ++i)
	{
		if (al_fputc(file, ' ') == EOF)
		{
			return -1;
		}
	
		if (0 != xml_document_write_attribute(file, &attribute[i]))
		{
			return -1;
		}
	}

	return 0;
}

int32_t xml_document_write_element(ALLEGRO_FILE* file, const xml_element_t* element)
{
	bool closed = !element->m_children;

	if (0 != file_write_indent(file))
	{
		return -1;
	}

	if (al_fputc(file, '<') == EOF)
	{
		return -1;
	}

	if (0 != file_write_ustr(file, element->m_name))
	{
		return -1;
	}

	if (element->m_attributes)
	{
		size_t size = ogle_darray_size(element->m_attributes);
		if (0 != xml_document_write_attribute_list(file, element->m_attributes, size))
		{
			return -1;
		}
	}

	if (closed)
	{
		if (al_fputc(file, '/') == EOF)
		{
			return -1;
		}

		if (al_fputc(file, '>') == EOF)
		{
			return -1;
		}

		return 0;
	}

	if (al_fputc(file, '>') == EOF)
	{
		return -1;
	}

	if (xml_document_write_children(file, element->m_children, ogle_darray_size(element->m_children)) != 0)
	{
		return -1;
	}

	if (file_write_stringview(file, XML_ELEMENT_END_TAG) != 0)
	{
		return -1;
	}

	if (0 != file_write_ustr(file, element->m_name))
	{
		return -1;
	}

	if (al_fputc(file, '>') == EOF)
	{
		return -1;
	}

	return 0;
}

int32_t xml_document_write_comment(ALLEGRO_FILE* file, const ALLEGRO_USTR* comment)
{
	if (0 != file_write_indent(file))
	{
		return -1;
	}

	if (al_fputs(file, "<!--") == EOF)
	{
		return -1;
	}

	if (0 != file_write_ustr(file, comment))
	{
		return -1;
	}

	if (al_fputs(file, "-->") == EOF)
	{
		return -1;
	}

	return 0;
}

int32_t xml_document_write_child(ALLEGRO_FILE* file, const xml_child_t* child)
{
	switch (child->m_type)
	{
	case XML_ELEMENT_CHILD_TYPE_ELEMENT:
		return xml_document_write_element(file, &child->m_element);
	case XML_ELEMENT_CHILD_TYPE_COMMENT:
		return xml_document_write_comment(file, child->m_comment);
	case XML_ELEMENT_CHILD_TYPE_TEXT:
		return file_write_ustr(file, child->m_text);
	default:
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "xml_document_write_child: unknown child type");
		return -1;
	}
}
int32_t xml_document_write_children(ALLEGRO_FILE* file, const xml_child_t* children, size_t n)
{
	++g_indent_level;

	for (size_t i = 0; i < n; ++i)
	{
		const xml_child_t* child = &children[i];

		if (child->m_type != XML_ELEMENT_CHILD_TYPE_TEXT)
		{
			if (al_fputc(file, '\n') == EOF)
			{
				return -1;
			}
		}

		if (0 != xml_document_write_child(file, child))
		{
			return -1;
		}
	}

	--g_indent_level;

	if (children[n - 1].m_type != XML_ELEMENT_CHILD_TYPE_TEXT)
	{
		if (al_fputc(file, '\n') == EOF)
		{
			return -1;
		}

		if (file_write_indent(file) != 0)
		{
			return -1;
		}
	}

	return 0;
}

int32_t xml_document_write_header(ALLEGRO_FILE* file, const xml_document_t* document)
{
	if (file_write_stringview(file, XML_HEADER_START_TAG) != 0)
	{
		return -1;
	}

	if (al_fputc(file, ' ') == EOF)
	{
		return -1;
	}

	if (file_write_stringview(file, XML_DOCUMENT_VERSION_NAME_STRING) != 0)
	{
		return -1;
	}

	if (al_fputc(file, '=') == EOF)
	{
		return -1;
	}

	if (file_write_quoted_value(file, document->m_version) != 0)
	{
		return -1;
	}

	if (al_fputc(file, ' ') == EOF)
	{
		return -1;
	}

	if (file_write_stringview(file, XML_DOCUMENT_ENCODING_NAME_STRING) != 0)
	{
		return -1;
	}

	if (al_fputc(file, '=') == EOF)
	{
		return -1;
	}

	if (file_write_quoted_value(file, document->m_encoding) != 0)
	{
		return -1;
	}

	if (al_fputc(file, ' ') == EOF)
	{
		return -1;
	}

	if (file_write_stringview(file, XML_HEADER_END_TAG) != 0)
	{
		return -1;
	}

	return 0;
}

int32_t xml_document_write_to_file(ALLEGRO_FILE* file, const xml_document_t* document)
{
	g_indent_level = 0;

	if (0 != xml_document_write_header(file, document))
	{
		return -1;
	}

	g_indent_level = -1;

	if (0 != xml_document_write_children(file, document->m_children, ogle_darray_size(document->m_children)))
	{
		return -1;
	}

	g_indent_level = 0;

	return 0;
}

int32_t xml_document_save_to_file(const char* filename, const xml_document_t* document)
{
	ALLEGRO_FILE* file = NULL;
	int32_t result = 0;

	if (NULL == filename)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_save_document: filename is NULL");
		return -1;
	}

	if (NULL == document)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_save_document: document is NULL");
		return -1;
	}

	file = al_fopen(filename, "wb");

	if (NULL == file)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "s_xml_save_document: failed to open file: %s", filename);
		return -1;
	}

	result = xml_document_write_to_file(file, document);

	al_fclose(file);

	return result;
}
