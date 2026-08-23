#ifndef _HEADER_GUARD_LIBXML_H_
#define _HEADER_GUARD_LIBXML_H_

#include <allegro5/allegro5.h>
#include <libogle.h>
#include <stdint.h>

enum XML_ELEMENT_CHILD_TYPE
{
	XML_ELEMENT_CHILD_TYPE_INVALID = -1,
	XML_ELEMENT_CHILD_TYPE_COMMENT,
	XML_ELEMENT_CHILD_TYPE_ELEMENT,
	XML_ELEMENT_CHILD_TYPE_TEXT
};

/// <summary>
/// XML attribute structure.
/// </summary>
typedef struct xml_attribute_tag_t xml_attribute_t;

/// <summary>
/// XML element structure.
/// </summary>
typedef struct xml_element_tag_t xml_element_t;

/// <summary>
/// XML child structure.
/// </summary>
typedef struct xml_child_tag_t xml_child_t;

/// <summary>
/// XML document structure.
/// </summary>
typedef struct xml_document_tag_t xml_document_t;

/// <summary>
/// Sets the name and value of the XML attribute to NULL.
/// </summary>
/// <param name="attribute">The XML attribute to zero.</param>
/// <returns>None.</returns>
void xml_attribute_zero(xml_attribute_t* attribute);

/// <summary>
/// Clears the XML attribute, freeing any allocated memory for the name and value. Sets the name and value to NULL.
/// </summary>
/// <param name="attribute">The XML attribute to clear.</param>
/// <returns>None.</returns>
void xml_attribute_clear(xml_attribute_t* attribute);

/// <summary>
/// Allocates and initializes a new empty XML attribute structure. The name and value are set to NULL.
/// </summary>
/// <returns>A pointer to the newly created XML attribute.</returns>
xml_attribute_t* xml_attribute_create_empty();

/// <summary>
/// Allocates and initializes a new XML attribute structure with the specified name and value.
/// </summary>
/// <param name="name">The name of the XML attribute.</param>
/// <param name="value">The value of the XML attribute.</param>
/// <returns>A pointer to the newly created XML attribute.</returns>
xml_attribute_t* xml_attribute_create(o_stringview_t name, o_stringview_t value);

/// <summary>
/// Destroys the XML attribute, freeing any allocated memory.
/// </summary>
/// <param name="attribute">The XML attribute to destroy.</param>
/// <returns>None.</returns>
void xml_attribute_destroy(xml_attribute_t* attribute);

/// <summary>
/// Checks if the XML attribute is empty (both name and value are NULL).
/// </summary>
/// <param name="attribute">The XML attribute to check.</param>
/// <returns>True if the XML attribute is empty, false otherwise.</returns>
bool xml_attribute_is_empty(const xml_attribute_t* attribute);

/// <summary>
/// Sets the name of the XML attribute.
/// </summary>
/// <param name="attribute">The XML attribute to modify.</param>
/// <param name="name">The new name for the XML attribute.</param>
/// <returns>True if the name was successfully set, false otherwise.</returns>
bool xml_attribute_set_name(xml_attribute_t* attribute, o_stringview_t name);

/// <summary>
/// Sets the value of the XML attribute.
/// </summary>
/// <param name="attribute">The XML attribute to modify.</param>
/// <param name="value">The new value for the XML attribute.</param>
/// <returns>True if the value was successfully set, false otherwise.</returns>
bool xml_attribute_set_value(xml_attribute_t* attribute, o_stringview_t value);

/// <summary>
/// Gets the name of the XML attribute.
/// </summary>
/// <param name="attribute">The XML attribute to query.</param>
/// <returns>The name of the XML attribute.</returns>
o_stringview_t xml_attribute_get_name(const xml_attribute_t* attribute);

/// <summary>
/// Gets the value of the XML attribute.
/// </summary>
/// <param name="attribute">The XML attribute to query.</param>
/// <returns>The value of the XML attribute.</returns>
o_stringview_t xml_attribute_get_value(const xml_attribute_t* attribute);

/// <summary>
/// Zeros out the XML element, setting its name to NULL and clearing any attributes or children.
/// </summary>
/// <param name="element">The XML element to zero out.</param>
/// <returns>None.</returns>
void xml_element_zero(xml_element_t* element);

/// <summary>
/// Clears the XML element, removing all attributes and children.
/// </summary>
/// <param name="element">The XML element to clear.</param>
/// <returns>None.</returns>
void xml_element_clear(xml_element_t* element);

/// <summary>
/// Creates a new empty XML element.
/// </summary>
/// <returns>A pointer to the newly created XML element.</returns>
xml_element_t* xml_element_create_empty();

/// <summary>
/// Creates a new XML element with the specified name.
/// </summary>
/// <param name="name">The name of the XML element to create.</param>
/// <returns>A pointer to the newly created XML element.</returns>
xml_element_t* xml_element_create(o_stringview_t name);

/// <summary>
/// Destroys the XML element, freeing any allocated memory.
/// </summary>
/// <param name="element">The XML element to destroy.</param>
/// <returns>None.</returns>
void xml_element_destroy(xml_element_t* element);

/// <summary>
/// Checks if the XML element is empty (name is NULL and has no attributes or children).
/// </summary>
/// <param name="element">The XML element to check.</param>
/// <returns>True if the XML element is empty, false otherwise.</returns>
bool xml_element_is_empty(const xml_element_t* element);

/// <summary>
/// Sets the name of the XML element.
/// </summary>
/// <param name="element">The XML element to modify.</param>
/// <param name="name">The new name for the XML element.</param>
/// <returns>True if the name was successfully set, false otherwise.</returns>
bool xml_element_set_name(xml_element_t* element, o_stringview_t name);

/// <summary>
/// Gets the name of the XML element.
/// </summary>
/// <param name="element">The XML element to query.</param>
/// <returns>The name of the XML element.</returns>
o_stringview_t xml_element_get_name(const xml_element_t* element);

/// <summary>
/// Checks if the XML element has any attributes.
/// </summary>
/// <param name="element">The XML element to check.</param>
/// <returns>True if the XML element has attributes, false otherwise.</returns>
bool xml_element_has_attributes(const xml_element_t* element);

/// <summary>
/// Gets the number of attributes in the XML element.
/// </summary>
/// <param name="element">The XML element to query.</param>
/// <returns>The number of attributes in the XML element.</returns>
size_t xml_element_get_attribute_count(const xml_element_t* element);

/// <summary>
/// Gets the attribute at the specified index from the XML element.
/// </summary>
/// <param name="element">The XML element to query.</param>
/// <param name="index">The index of the attribute to retrieve.</param>
/// <returns>A pointer to the XML attribute at the specified index, or NULL if the index is out of bounds.</returns>
xml_attribute_t* xml_element_get_attribute(const xml_element_t* element, size_t index);

/// <summary>
/// Gets the attribute at the specified index from the XML element (const version).
/// </summary>
/// <param name="element">The XML element to query.</param>
/// <param name="index">The index of the attribute to retrieve.</param>
/// <returns>A const pointer to the XML attribute at the specified index, or NULL if the index is out of bounds.</returns>
const xml_attribute_t* xml_element_get_attribute_const(const xml_element_t* element, size_t index);

/// <summary>
/// Adds an attribute to the XML element.
/// </summary>
/// <param name="element">The XML element to modify.</param>
/// <param name="attribute">The XML attribute to add.</param>
/// <returns>True if the attribute was successfully added, false otherwise.</returns>
bool xml_element_add_attribute(xml_element_t* element, xml_attribute_t* attribute);

/// <summary>
/// Checks if the XML element has any children.
/// </summary>
/// <param name="element">The XML element to check.</param>
/// <returns>True if the XML element has children, false otherwise.</returns>
bool xml_element_has_children(const xml_element_t* element);

/// <summary>
/// Gets the number of children in the XML element.
/// </summary>
/// <param name="element">The XML element to query.</param>
/// <returns>The number of children in the XML element.</returns>
size_t xml_element_get_child_count(const xml_element_t* element);

/// <summary>
/// Gets the child at the specified index from the XML element.
/// </summary>
/// <param name="element">The XML element to query.</param>
/// <param name="index">The index of the child to retrieve.</param>
/// <returns>A pointer to the XML child at the specified index, or NULL if the index is out of bounds.</returns>
xml_child_t* xml_element_get_child(const xml_element_t* element, size_t index);

/// <summary>
/// Gets the child at the specified index from the XML element (const version).
/// </summary>
/// <param name="element">The XML element to query.</param>
/// <param name="index">The index of the child to retrieve.</param>
/// <returns>A const pointer to the XML child at the specified index, or NULL if the index is out of bounds.</returns>
const xml_child_t* xml_element_get_child_const(const xml_element_t* element, size_t index);

/// <summary>
/// Adds a child to the XML element.
/// </summary>
/// <param name="element">The XML element to modify.</param>
/// <param name="child">The XML child to add.</param>
/// <returns>True if the child was successfully added, false otherwise.</returns>
bool xml_element_add_child(xml_element_t* element, xml_child_t* child);

/// <summary>
/// Adds a text child to the XML element.
/// </summary>
/// <param name="element">The XML element to modify.</param>
/// <param name="text">The text content to add as a child.</param>
/// <returns>True if the text child was successfully added, false otherwise.</returns>
bool xml_element_add_child_text(xml_element_t* element, o_stringview_t text);

/// <summary>
/// Adds a comment child to the XML element.
/// </summary>
/// <param name="element">The XML element to modify.</param>
/// <param name="comment">The comment content to add as a child.</param>
/// <returns>True if the comment child was successfully added, false otherwise.</returns>
bool xml_element_add_child_comment(xml_element_t* element, o_stringview_t comment);

/// <summary>
/// Adds an element as a child to the XML element.
/// </summary>
/// <param name="element">The XML element to modify.</param>
/// <param name="child_element">The XML element to add as a child.</param>
/// <returns>True if the child element was successfully added, false otherwise.</returns>
bool xml_element_add_child_element(xml_element_t* element, const xml_element_t* child_element);

/// <summary>
/// Zeros out the XML child, setting all fields to their default values.
/// </summary>
/// <param name="child">The XML child to zero out.</param>
/// <returns>None.</returns>
void xml_child_zero(xml_child_t* child);

/// <summary>
/// Clears the XML child, freeing any allocated memory.
/// </summary>
/// <param name="child">The XML child to clear.</param>
/// <returns>None.</returns>
void xml_child_clear(xml_child_t* child);

/// <summary>
/// Creates a new empty XML child.
/// </summary>
/// <returns>A pointer to the newly created XML child.</returns>
xml_child_t* xml_child_create_empty();

/// <summary>
/// Creates a new XML child with text content.
/// </summary>
/// <param name="text">The text content for the XML child.</param>
/// <returns>A pointer to the newly created XML child.</returns>
xml_child_t* xml_child_create_text(o_stringview_t text);

/// <summary>
/// Creates a new XML child with comment content.
/// </summary>
/// <param name="comment">The comment content for the XML child.</param>
/// <returns>A pointer to the newly created XML child.</returns>
xml_child_t* xml_child_create_comment(o_stringview_t comment);

/// <summary>
/// Creates a new XML child from an XML element.
/// </summary>
/// <param name="element">The XML element to create a child from.</param>
/// <returns>A pointer to the newly created XML child.</returns>
xml_child_t* xml_child_create_element(const xml_element_t* element);

/// <summary>
/// Destroys the XML child, freeing any allocated memory.
/// </summary>
/// <param name="child">The XML child to destroy.</param>
/// <returns>None.</returns>
void xml_child_destroy(xml_child_t* child);

/// <summary>
/// Checks if the XML child is empty.
/// </summary>
/// <param name="child">The XML child to check.</param>
/// <returns>True if the XML child is empty, false otherwise.</returns>
bool xml_child_is_empty(const xml_child_t* child);

/// <summary>
/// Gets the type of the XML child (XML_ELEMENT_CHILD_TYPE).
/// </summary>
/// <param name="child">The XML child to query.</param>
/// <returns>The type of the XML child.</returns>
int32_t xml_child_get_type(const xml_child_t* child);

/// <summary>
/// Gets the text content of the XML child.
/// </summary>
/// <param name="child">The XML child to query.</param>
/// <returns>The text content of the XML child, or empty if not a text child.</returns>
o_stringview_t xml_child_get_text(const xml_child_t* child);

/// <summary>
/// Gets the comment content of the XML child.
/// </summary>
/// <param name="child">The XML child to query.</param>
/// <returns>The comment content of the XML child, or empty if not a comment child.</returns>
o_stringview_t xml_child_get_comment(const xml_child_t* child);

/// <summary>
/// Gets the XML element from the XML child.
/// </summary>
/// <param name="child">The XML child to query.</param>
/// <returns>A pointer to the XML element, or NULL if not an element child.</returns>
xml_element_t* xml_child_get_element(xml_child_t* child);

/// <summary>
/// Gets the XML element from the XML child (const version).
/// </summary>
/// <param name="child">The XML child to query.</param>
/// <returns>A const pointer to the XML element, or NULL if not an element child.</returns>
const xml_element_t* xml_child_get_element_const(const xml_child_t* child);

/// <summary>
/// Zeros out the XML document, setting all fields to their default values.
/// </summary>
/// <param name="document">The XML document to zero out.</param>
/// <returns>None.</returns>
void xml_document_zero(xml_document_t* document);

/// <summary>
/// Clears the XML document, freeing any allocated memory.
/// </summary>
/// <param name="document">The XML document to clear.</param>
/// <returns>None.</returns>
void xml_document_clear(xml_document_t* document);

/// <summary>
/// Creates a new empty XML document.
/// </summary>
/// <returns>A pointer to the newly created XML document.</returns>
xml_document_t* xml_document_create_empty();

/// <summary>
/// Creates a new XML document with the specified version and encoding.
/// </summary>
/// <param name="version">The XML version (e.g., "1.0").</param>
/// <param name="encoding">The character encoding (e.g., "UTF-8").</param>
/// <returns>A pointer to the newly created XML document.</returns>
xml_document_t* xml_document_create(o_stringview_t version, o_stringview_t encoding);

/// <summary>
/// Destroys the XML document, freeing any allocated memory.
/// </summary>
/// <param name="document">The XML document to destroy.</param>
/// <returns>None.</returns>
void xml_document_destroy(xml_document_t* document);

/// <summary>
/// Checks if the XML document is empty.
/// </summary>
/// <param name="document">The XML document to check.</param>
/// <returns>True if the XML document is empty, false otherwise.</returns>
bool xml_document_is_empty(const xml_document_t* document);

/// <summary>
/// Sets the version of the XML document.
/// </summary>
/// <param name="document">The XML document to modify.</param>
/// <param name="version">The new version for the XML document.</param>
/// <returns>True if the version was successfully set, false otherwise.</returns>
bool xml_document_set_version(xml_document_t* document, o_stringview_t version);

/// <summary>
/// Gets the version of the XML document.
/// </summary>
/// <param name="document">The XML document to query.</param>
/// <returns>The version of the XML document.</returns>
o_stringview_t xml_document_get_version(const xml_document_t* document);

/// <summary>
/// Sets the encoding of the XML document.
/// </summary>
/// <param name="document">The XML document to modify.</param>
/// <param name="encoding">The new encoding for the XML document.</param>
/// <returns>True if the encoding was successfully set, false otherwise.</returns>
bool xml_document_set_encoding(xml_document_t* document, o_stringview_t encoding);

/// <summary>
/// Gets the encoding of the XML document.
/// </summary>
/// <param name="document">The XML document to query.</param>
/// <returns>The encoding of the XML document.</returns>
o_stringview_t xml_document_get_encoding(const xml_document_t* document);

/// <summary>
/// Checks if the XML document has any children.
/// </summary>
/// <param name="document">The XML document to check.</param>
/// <returns>True if the XML document has children, false otherwise.</returns>
bool xml_document_has_children(const xml_document_t* document);

/// <summary>
/// Gets the number of children in the XML document.
/// </summary>
/// <param name="document">The XML document to query.</param>
/// <returns>The number of children in the XML document.</returns>
size_t xml_document_get_child_count(const xml_document_t* document);

/// <summary>
/// Gets the child at the specified index from the XML document.
/// </summary>
/// <param name="document">The XML document to query.</param>
/// <param name="index">The index of the child to retrieve.</param>
/// <returns>A pointer to the XML child at the specified index, or NULL if the index is out of bounds.</returns>
xml_child_t* xml_document_get_child(const xml_document_t* document, size_t index);

/// <summary>
/// Gets the child at the specified index from the XML document (const version).
/// </summary>
/// <param name="document">The XML document to query.</param>
/// <param name="index">The index of the child to retrieve.</param>
/// <returns>A const pointer to the XML child at the specified index, or NULL if the index is out of bounds.</returns>
const xml_child_t* xml_document_get_child_const(const xml_document_t* document, size_t index);

/// <summary>
/// Gets the root element of the XML document.
/// </summary>
/// <param name="document">The XML document to query.</param>
/// <returns>A pointer to the root XML element, or NULL if the document has no root element.</returns>
xml_element_t* xml_document_get_root_element(xml_document_t* document);

/// <summary>
/// Gets the root element of the XML document (const version).
/// </summary>
/// <param name="document">The XML document to query.</param>
/// <returns>A const pointer to the root XML element, or NULL if the document has no root element.</returns>
const xml_element_t* xml_document_get_root_element_const(const xml_document_t* document);






/// <summary>
/// Adds a child to the XML document.
/// </summary>
/// <param name="document">The XML document to modify.</param>
/// <param name="child">The XML child to add.</param>
/// <returns>True if the child was successfully added, false otherwise.</returns>
bool xml_document_add_child(xml_document_t* document, const xml_child_t* child);

/// <summary>
/// Adds a text child to the XML document.
/// </summary>
/// <param name="document">The XML document to modify.</param>
/// <param name="text">The text content to add as a child.</param>
/// <returns>True if the text child was successfully added, false otherwise.</returns>
bool xml_document_add_child_text(xml_document_t* document, o_stringview_t text);

/// <summary>
/// Adds a comment child to the XML document.
/// </summary>
/// <param name="document">The XML document to modify.</param>
/// <param name="comment">The comment content to add as a child.</param>
/// <returns>True if the comment child was successfully added, false otherwise.</returns>
bool xml_document_add_child_comment(xml_document_t* document, o_stringview_t comment);

/// <summary>
/// Adds an element as a child to the XML document.
/// </summary>
/// <param name="document">The XML document to modify.</param>
/// <param name="child_element">The XML element to add as a child.</param>
/// <returns>True if the child element was successfully added, false otherwise.</returns>
bool xml_document_add_child_element(xml_document_t* document, const xml_element_t* child_element);

/// <summary>
/// Reads an XML document from an Allegro file handle.
/// </summary>
/// <param name="file">The Allegro file handle to read from.</param>
/// <param name="document">Pointer to receive the newly created XML document.</param>
/// <returns>0 on success, non-zero error code on failure.</returns>
int32_t xml_document_read_from_file(ALLEGRO_FILE* file, xml_document_t** document);

/// <summary>
/// Loads an XML document from a file.
/// </summary>
/// <param name="filename">The path to the file to load.</param>
/// <param name="document">Pointer to receive the newly created XML document.</param>
/// <returns>0 on success, non-zero error code on failure.</returns>
int32_t xml_document_load_from_file(const char* filename, xml_document_t** document);

/// <summary>
/// Writes an XML document to an Allegro file handle.
/// </summary>
/// <param name="file">The Allegro file handle to write to.</param>
/// <param name="document">The XML document to write.</param>
/// <returns>0 on success, non-zero error code on failure.</returns>
int32_t xml_document_write_to_file(ALLEGRO_FILE* file, const xml_document_t* document);

/// <summary>
/// Saves an XML document to a file.
/// </summary>
/// <param name="filename">The path to the file to save to.</param>
/// <param name="document">The XML document to save.</param>
/// <returns>0 on success, non-zero error code on failure.</returns>
int32_t xml_document_save_to_file(const char* filename, const xml_document_t* document);

#endif // !_HEADER_GUARD_LIBXML_H_
