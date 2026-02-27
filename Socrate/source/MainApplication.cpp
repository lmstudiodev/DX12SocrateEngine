#include "pch.h"
#include "MainApplication.h"
#include <memory>

namespace SOCRATE
{
	LRESULT CALLBACK wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
	{
		switch (msg)
		{
		case WM_NCCREATE:
		{
			LPCREATESTRUCT param = reinterpret_cast<LPCREATESTRUCT>(lParam);
			MainApplication* ma = reinterpret_cast<MainApplication*>(param->lpCreateParams);
			SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(ma));
			break;
		}
		case WM_CREATE:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnCreate(hwnd);
			break;
		}
		case WM_DESTROY:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnDestroy(hwnd);
			return 0;
		}
		case WM_KEYDOWN:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnKeyDown(wParam, lParam);

			return 0;
		}
		case WM_KEYUP:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnKeyUp(wParam, lParam);

			return 0;
		}
		case WM_CHAR:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnChar(wParam, lParam);

			return 0;
		}
		case WM_MOUSEMOVE:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnMouseMove(lParam);

			return 0;
		}
		case WM_LBUTTONDOWN:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnLeftMouseButtonDown(lParam);

			return 0;
		}
		case WM_RBUTTONDOWN:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnRightMouseButtonDown(lParam);

			return 0;
		}
		case WM_MBUTTONDOWN:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnMiddleMouseButtonDown(lParam);

			return 0;
		}
		case WM_LBUTTONUP:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnLeftMouseButtonUp(lParam);

			return 0;
		}
		case WM_RBUTTONUP:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnRightMouseButtonUp(lParam);

			return 0;
		}
		case WM_MBUTTONUP:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnMiddleMouseButtonUp(lParam);

			return 0;
		}
		case WM_MOUSEWHEEL:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnMouseWheel(wParam, lParam);

			return 0;
		}
		case WM_INPUT:
		{
			MainApplication* ma = reinterpret_cast<MainApplication*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
			ma->OnInput(lParam);

			return DefWindowProc(hwnd, msg, wParam, lParam);
		}
		default:
			return DefWindowProc(hwnd, msg, wParam, lParam);
		}

		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	
	MainApplication::MainApplication()
	{
		static bool raw_input_initialized = false;

		if (raw_input_initialized == false)
		{
			RAWINPUTDEVICE rid;

			rid.usUsagePage = 0x01;
			rid.usUsage = 0x02;
			rid.dwFlags = 0;
			rid.hwndTarget = NULL;


			if (RegisterRawInputDevices(&rid, 1, sizeof(rid)) == false)
			{
				SC_LOG_ERROR("Failed to register raw input devices.");
				exit(-1);
			}

			raw_input_initialized = true;
		}
	}

	bool MainApplication::Initialize(int width, int height)
	{
		m_timer.Start();
		
		this->m_width = width;
		this->m_height = height;

		if (!RegisterAppWindow())
			return false;
		
		if (!CreateAppWindow())
			return false;

		ShowWindow(m_hwnd, SW_SHOW);
		UpdateWindow(m_hwnd);

		m_isRunning = true;

		SC_LOG_INFO("Engine ready and started.");

		return m_isRunning;
	}

	bool MainApplication::ProcessMessage()
	{
		MSG msg;

		ZeroMemory(&msg, sizeof(MSG));

		while (PeekMessage(&msg, m_hwnd, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		if (msg.message == WM_NULL)
		{
			if (!IsWindow(this->m_hwnd))
			{
				this->m_hwnd = NULL;
				return false;
			}
		}

		return true;
	}

	void MainApplication::Update()
	{
		float dt = m_timer.GetMillisecondsElapsed();
		m_timer.Restart();
		
		while (!keyboard.CharBufferIsEmpty())
		{
			unsigned char c = keyboard.ReadChar();
		}

		while (!keyboard.KeyboardEventBufferIsEmpty())
		{
			KeyboardEvent kbe = keyboard.ReadKey();

			unsigned char keycode = kbe.GetKeycode();
		}

		while (!mouse.EventBufferIsEmpty())
		{
			MouseEvent me = mouse.ReadEvent();

			if (mouse.IsRightDown())
			{
				if (me.GetType() == MouseEvent::MouseEventType::RAW_MOVE)
				{
					this->m_rendered.m_camera.AdjustRotation((float)me.GetPosY() * 0.01f, (float)me.GetPosX() * 0.01f, 0.0f);
				}
			}
		}

		const float cameraSpeed = 0.003f;

		if (keyboard.KeyIsPressed('W'))
		{
			this->m_rendered.m_camera.AdjustPosition(this->m_rendered.m_camera.GetForwardVector() * cameraSpeed * dt);
		}

		if (keyboard.KeyIsPressed('S'))
		{
			this->m_rendered.m_camera.AdjustPosition(this->m_rendered.m_camera.GetBackwardVector() * cameraSpeed * dt);
		}

		if (keyboard.KeyIsPressed('A'))
		{
			this->m_rendered.m_camera.AdjustPosition(this->m_rendered.m_camera.GetLeftVector() * cameraSpeed * dt);
		}

		if (keyboard.KeyIsPressed('D'))
		{
			this->m_rendered.m_camera.AdjustPosition(this->m_rendered.m_camera.GetRightVector() * cameraSpeed * dt);
		}

		if (keyboard.KeyIsPressed('D'))
		{
			this->m_rendered.m_camera.AdjustPosition(this->m_rendered.m_camera.GetRightVector() * cameraSpeed * dt);
		}
	}

	void MainApplication::Render()
	{
		m_rendered.Render();
	}

	bool MainApplication::RegisterAppWindow()
	{
		WNDCLASS wndclass{};
		wndclass.lpszClassName = L"BaseWindowClass";
		wndclass.style = 0;
		wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
		wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
		wndclass.hbrBackground = (HBRUSH)COLOR_WINDOW;
		wndclass.lpszMenuName = 0;
		wndclass.hInstance = 0;
		wndclass.lpfnWndProc = wndProc;
		wndclass.cbClsExtra = 0;
		wndclass.cbWndExtra = 0;

		if (!RegisterClass(&wndclass))
		{
			SC_LOG_ERROR("Window registration failed.");
			return false;
		}
		
		SC_LOG_INFO("Window registration success.");
		
		return true;
	}
	bool MainApplication::CreateAppWindow()
	{
		m_hwnd = CreateWindow(
			L"BaseWindowClass",
			L"SOCRATE D3D12 Engine Demo - V. 0.0.1",
			WS_OVERLAPPEDWINDOW,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			m_width,
			m_height,
			NULL,
			NULL,
			NULL,
			this
		);

		if (m_hwnd == NULL)
		{
			SC_LOG_ERROR("Window creation failed.");
			return false;
		}
		
		return true;
	}

	void MainApplication::OnCreate(HWND hwnd)
	{
		SC_LOG_INFO("Window creation success.");

		bool result = m_rendered.Initialize(hwnd, m_width, m_height);
	}

	void MainApplication::OnDestroy(HWND hwnd)
	{
		m_isRunning = false;
		SC_LOG_INFO("Window destroyed");
	}

	void MainApplication::OnKeyUp(WPARAM wParam, LPARAM lParam)
	{
		unsigned char keycode = static_cast<unsigned char>(wParam);

		keyboard.OnKeyReleased(keycode);
	}

	void MainApplication::OnChar(WPARAM wParam, LPARAM lParam)
	{
		unsigned char c = static_cast<unsigned char>(wParam);

		if (keyboard.IsCharAutoRepeat())
		{
			keyboard.OnChar(c);
		}
		else
		{
			const bool wasPressed = lParam & 0x40000000;

			if (!wasPressed)
			{
				keyboard.OnChar(c);
			}
		}
	}

	void MainApplication::OnMouseMove(LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		mouse.OnMouseMove(x, y);
	}

	void MainApplication::OnLeftMouseButtonDown(LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		mouse.OnLeftButtonpressed(x, y);
	}

	void MainApplication::OnRightMouseButtonDown(LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		mouse.OnRightButtonPresed(x, y);
	}

	void MainApplication::OnMiddleMouseButtonDown(LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		mouse.OnMiddleButtonPressed(x, y);
	}

	void MainApplication::OnLeftMouseButtonUp(LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		mouse.OnLeftButtonReleased(x, y);
	}

	void MainApplication::OnRightMouseButtonUp(LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		mouse.OnRightButtonReleased(x, y);
	}

	void MainApplication::OnMiddleMouseButtonUp(LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		mouse.OnMiddleButtonReleased(x, y);
	}

	void MainApplication::OnMouseWheel(WPARAM wParam, LPARAM lParam)
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		if (GET_WHEEL_DELTA_WPARAM(wParam) > 0)
		{
			mouse.OnWheelUp(x, y);
		}
		else if (GET_WHEEL_DELTA_WPARAM(wParam) < 0)
		{
			mouse.OnWheelDown(x, y);
		}
	}

	void MainApplication::OnInput(LPARAM lParam)
	{
		UINT dataSize;

		GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, NULL, &dataSize, sizeof(RAWINPUTHEADER));

		if (dataSize > 0)
		{
			std::unique_ptr<BYTE[]> rawData = std::make_unique<BYTE[]>(dataSize);

			if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, rawData.get(), &dataSize, sizeof(RAWINPUTHEADER)) == dataSize)
			{
				RAWINPUT* rw = reinterpret_cast<RAWINPUT*>(rawData.get());

				if (rw->header.dwType == RIM_TYPEMOUSE)
				{
					mouse.OnMouseMoveRaw(rw->data.mouse.lLastX, rw->data.mouse.lLastY);
				}
			}
		}
	}

	void MainApplication::OnKeyDown(WPARAM wParam, LPARAM lParam)
	{
		unsigned char keycode = static_cast<unsigned char>(wParam);

		if (keyboard.IsKeyAutoRepeat())
		{
			keyboard.OnKeyPressed(keycode);
		}
		else
		{
			const bool wasPressed = lParam & 0x40000000;

			if (!wasPressed)
			{
				keyboard.OnKeyPressed(keycode);
			}
		}
	}

	void MainApplication::ShutDown()
	{
		m_rendered.ShutDown();

		SC_LOG_INFO("Engine stopped.");
	}
}