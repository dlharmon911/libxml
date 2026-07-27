#ifndef _HEADER_GUARD_LIBXML_SHARED_H_
#define _HEADER_GUARD_LIBXML_SHARED_H_

#include <allegro5/allegro5.h>
#include <libogle.h>
#include <stdint.h>
#include "libxml.h"


struct xml_attribute_tag_t
{
	ALLEGRO_USTR* m_name;
	ALLEGRO_USTR* m_value;
};

struct xml_element_tag_t
{
	ALLEGRO_USTR* m_name;
	xml_attribute_t* m_attributes;
	xml_child_t* m_children;
};

struct xml_child_tag_t
{
	int32_t m_type;
	union
	{
		void* m_data;
		ALLEGRO_USTR* m_text;
		ALLEGRO_USTR* m_comment;
		xml_element_t m_element;
	};
};

struct xml_document_tag_t
{
	xml_child_t* m_children;
	ALLEGRO_USTR* m_version;
	ALLEGRO_USTR* m_encoding;
};

static const o_stringview_t XML_DOCUMENT_VERSION_NAME_STRING = { "version", 7 };
static const o_stringview_t XML_DOCUMENT_DEFAULT_VERSION_VALUE_STRING = { "1.0", 3 };
static const o_stringview_t XML_DOCUMENT_ENCODING_NAME_STRING = { "encoding", 8 };
static const o_stringview_t XML_DOCUMENT_DEFAULT_ENCODING_VALUE_STRING = { "utf-8", 5 };
static const o_stringview_t XML_HEADER_START_TAG = { "<?xml", 5 };
static const o_stringview_t XML_HEADER_END_TAG = { "?>", 2 };
static const o_stringview_t XML_COMMENT_START_TAG = { "<!--", 4 };
static const o_stringview_t XML_COMMENT_END_TAG = { "-->", 3 };
static const o_stringview_t XML_ELEMENT_SELF_CLOSING_TAG = { "/>", 2 };
static const o_stringview_t XML_ELEMENT_END_TAG = { "</", 2 };

bool xml_is_name_start_char(int32_t c);
bool xml_is_name_char(int32_t c);
bool xml_is_whitespace(int32_t c);

#endif // !_HEADER_GUARD_LIBXML_SHARED_H_
