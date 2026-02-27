#pragma once
#include "EngineMin.h"
#include <Windows.h>
#include "RenderAPI/RenderAPI.h"
#include "KeyboardClass.h"
#include "MouseClass.h"
#include "Timer.h"

namespace SOCRATE
{
	class SC_API MainApplication
	{
	public:
		MainApplication();

		bool Initialize(int width, int height);
		bool ProcessMessage();
		void Update();
		void Render();

		void OnCreate(HWND hwnd);
		void OnDestroy(HWND hwnd);
		void OnKeyDown(WPARAM wParam, LPARAM lParam);
		void OnKeyUp(WPARAM wParam, LPARAM lParam);
		void OnChar(WPARAM wParam, LPARAM lParam);
		void OnMouseMove(LPARAM lParam);
		void OnLeftMouseButtonDown(LPARAM lParam);
		void OnRightMouseButtonDown(LPARAM lParam);
		void OnMiddleMouseButtonDown(LPARAM lParam);
		void OnLeftMouseButtonUp(LPARAM lParam);
		void OnRightMouseButtonUp(LPARAM lParam);
		void OnMiddleMouseButtonUp(LPARAM lParam);
		void OnMouseWheel(WPARAM wParam, LPARAM lParam);
		void OnInput(LPARAM lParam);

		void ShutDown();

		inline bool IsRunning() const { return m_isRunning; }

	private:
		bool RegisterAppWindow();
		bool CreateAppWindow();

	private:

		int m_width = 0;
		int m_height = 0;

		bool m_isRunning = false;

		HWND m_hwnd = nullptr;

		RenderAPI m_rendered;

		KeyboardClass keyboard;
		MouseClass mouse;

		Timer m_timer;
	};
}

