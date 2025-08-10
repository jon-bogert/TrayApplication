#pragma once

#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace xe
{
	class TrayApp
	{
	public:
		struct Data;
		struct WndProcContext;
		struct Event
		{
			enum Type
			{
				None = -1,
				Close = 0,
				MenuItem
			};
			Type type = Type::None;
			size_t menuItemIndex = 0;
		};

		struct Description
		{
			std::wstring title;
			int iconResource;
			std::vector<std::wstring> menuItems;
		};

		TrayApp() = default;
		~TrayApp() { Shutdown(); }

		void Initialize(const Description& desc);
		bool PollEvent(Event& event);
		void Shutdown();

		void Close() { m_isOpen = false; }
		bool IsOpen() { return m_isOpen; }

		int64_t __WndProc(const WndProcContext* ctx);

	private:
		Data* m_data;
		Event* m_activeEvent = nullptr;

		std::vector<std::wstring> m_menuItems;
		bool m_isOpen = true;
	};
}

