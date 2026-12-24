#pragma once

#include "core/application.h"

int main()
{
	Application* app = create_application();
	app->execute_lifecycle();
	delete app;

	return 0;
}