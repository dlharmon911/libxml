#include "internal/x_shared.h"

int32_t main(int32_t argc, char** argv)
{
	xml_document_t* document = NULL;

	al_init();

	if (xml_document_load_from_file("test.xml", &document) != 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "main: failed to load XML document from file");
		return -1;
	}

	if (xml_document_save_to_file("test_out.xml", document) != 0)
	{
		ogle_do_log(OGLE_LOG_LEVEL_ERROR, "main: failed to save XML document to file");
		xml_document_destroy(document);
		return -1;
	}

	xml_document_destroy(document);

	return 0;
}