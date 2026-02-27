#include "MainApplication.h"

int main()
{
	SOCRATE::MainApplication app;

	if (app.Initialize(1920, 1080))
	{
		while (app.IsRunning() && app.ProcessMessage())
		{
			app.Update();
			app.Render();
		}

		app.ShutDown();
	}

	return 0;
}