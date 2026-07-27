# libxml

A lightweight, cross-platform XML parsing and generation library written in C, designed for use with Allegro 5 game development framework and libogle.

## Features

- **XML Document Parsing**: Read and parse XML documents from files or file handles
- **XML Document Generation**: Create and write XML documents programmatically
- **Full DOM Support**: Work with XML elements, attributes, text nodes, and comments
- **Memory Management**: Clean, straightforward API with explicit creation and destruction functions
- **Allegro 5 Integration**: Native support for ALLEGRO_FILE handles
- **String View Support**: Uses `o_stringview_t` from libogle for efficient string handling
- **Type-Safe API**: Strongly typed structures for documents, elements, attributes, and children

## Requirements

- C compiler (C99 or later)
- [Allegro 5](https://liballeg.org/) library
- libogle library

## Installation

1. Clone the repository:
```bash
git clone <repository-url>
cd libxml
```

2. Build the project using your preferred build system (Visual Studio project included)

3. Link against libxml, Allegro 5, and libogle in your project

## API Overview

### XML Document

Create, load, and save XML documents:

```c
// Create a new XML document
xml_document_t* doc = xml_document_create(
    o_stringview_from_cstring("1.0"),
    o_stringview_from_cstring("UTF-8")
);

// Load from file
xml_document_t* loaded_doc;
int32_t result = xml_document_load_from_file("example.xml", &loaded_doc);

// Add content to document
xml_document_add_child_element(doc, root_element);

// Save to file
xml_document_save_to_file("output.xml", doc);

// Cleanup
xml_document_destroy(doc);
```

### XML Elements

Work with XML elements and their attributes:

```c
// Create an element
xml_element_t* element = xml_element_create(
    o_stringview_from_cstring("person")
);

// Add attributes
xml_attribute_t* attr = xml_attribute_create(
    o_stringview_from_cstring("id"),
    o_stringview_from_cstring("12345")
);
xml_element_add_attribute(element, attr);

// Add child elements
xml_element_t* name_element = xml_element_create(
    o_stringview_from_cstring("name")
);
xml_element_add_child_text(name_element, 
    o_stringview_from_cstring("John Doe"));
xml_element_add_child_element(element, name_element);

// Query attributes
size_t attr_count = xml_element_get_attribute_count(element);
const xml_attribute_t* first_attr = xml_element_get_attribute_const(element, 0);
```

### XML Attributes

Manage element attributes:

```c
// Create attribute
xml_attribute_t* attr = xml_attribute_create(
    o_stringview_from_cstring("version"),
    o_stringview_from_cstring("1.0")
);

// Get attribute properties
o_stringview_t name = xml_attribute_get_name(attr);
o_stringview_t value = xml_attribute_get_value(attr);

// Modify attribute
xml_attribute_set_value(attr, o_stringview_from_cstring("2.0"));

// Cleanup
xml_attribute_destroy(attr);
```

### XML Children

Work with different types of child nodes:

```c
// Create text child
xml_child_t* text_child = xml_child_create_text(
    o_stringview_from_cstring("Hello, World!")
);

// Create comment child
xml_child_t* comment_child = xml_child_create_comment(
    o_stringview_from_cstring("This is a comment")
);

// Create element child
xml_child_t* element_child = xml_child_create_element(some_element);

// Query child type
int32_t type = xml_child_get_type(text_child);
// Returns: XML_ELEMENT_CHILD_TYPE_TEXT, XML_ELEMENT_CHILD_TYPE_COMMENT, 
//          or XML_ELEMENT_CHILD_TYPE_ELEMENT

// Get child content based on type
o_stringview_t text = xml_child_get_text(text_child);
o_stringview_t comment = xml_child_get_comment(comment_child);
xml_element_t* elem = xml_child_get_element(element_child);
```

## Child Types

The library supports three types of XML children:

- `XML_ELEMENT_CHILD_TYPE_TEXT` - Text content nodes
- `XML_ELEMENT_CHILD_TYPE_COMMENT` - XML comment nodes
- `XML_ELEMENT_CHILD_TYPE_ELEMENT` - Nested XML element nodes
- `XML_ELEMENT_CHILD_TYPE_INVALID` - Invalid/uninitialized child

## Memory Management

All `create` functions allocate memory that must be freed with corresponding `destroy` functions:

- `xml_document_create()` → `xml_document_destroy()`
- `xml_element_create()` → `xml_element_destroy()`
- `xml_attribute_create()` → `xml_attribute_destroy()`
- `xml_child_create_*()` → `xml_child_destroy()`

Each structure also provides `zero()` and `clear()` functions for initialization and cleanup without deallocation.

## Example Usage

```c
#include <libxml.h>

int main(void) {
    // Create a new XML document
    xml_document_t* doc = xml_document_create(
        o_stringview_from_cstring("1.0"),
        o_stringview_from_cstring("UTF-8")
    );

    // Create root element
    xml_element_t* root = xml_element_create(
        o_stringview_from_cstring("catalog")
    );

    // Create a book element
    xml_element_t* book = xml_element_create(
        o_stringview_from_cstring("book")
    );

    // Add book attributes
    xml_attribute_t* isbn = xml_attribute_create(
        o_stringview_from_cstring("isbn"),
        o_stringview_from_cstring("978-0-123456-78-9")
    );
    xml_element_add_attribute(book, isbn);

    // Add book title
    xml_element_t* title = xml_element_create(
        o_stringview_from_cstring("title")
    );
    xml_element_add_child_text(title,
        o_stringview_from_cstring("The Great Adventure"));
    xml_element_add_child_element(book, title);

    // Add book to catalog
    xml_element_add_child_element(root, book);

    // Add root to document
    xml_document_add_child_element(doc, root);

    // Save to file
    xml_document_save_to_file("catalog.xml", doc);

    // Cleanup
    xml_document_destroy(doc);

    return 0;
}
```

## Project Structure

```
libxml/
├── include/
│   ├── libxml.h           # Public API header
│   └── internal/
│       └── x_shared.h     # Internal shared definitions
├── src/
│   ├── x_attribute.c      # Attribute implementation
│   ├── x_child.c          # Child node implementation
│   ├── x_document.c       # Document implementation
│   ├── x_element.c        # Element implementation
│   ├── x_grammar.c        # XML grammar/parsing utilities
│   ├── x_io_read.c        # XML reading/parsing functions
│   └── x_io_write.c       # XML writing/serialization functions
├── LICENSE.txt
└── README.md
```

## Building

### Visual Studio

Open `libxml.vcxproj` in Visual Studio and build the project.

### Other Build Systems

The library consists of C source files that can be compiled with any standard C compiler:

```bash
# Example compilation
gcc -c src/*.c -Iinclude -I<allegro5-include> -I<libogle-include>
ar rcs libxml.a *.o
```

## License

MIT License

Copyright (c) [year] [fullname]

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.

## Acknowledgments

- Built with [Allegro 5](https://liballeg.org/) game programming library
- Uses [libogle](https://github.com/dlharmon911/libogle) for string handling utilities
