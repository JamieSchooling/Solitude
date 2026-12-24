#pragma once

#include <variant>

#define EVENT_TYPES \
	X(WindowClose, ) \
	X(WindowResize, int width; int height;) \
	X(WindowMove, int pos_x; int pos_y;) \
	X(WindowFocusGained, ) \
	X(WindowFocusLost, ) \
	X(InputKey, int key; int action;) \
	X(InputMouseButton, int button; int action;) \
	X(InputMouseMove, double mouse_x; double mouse_y;)

enum class EventType
{
	None,
#define X(name, fields) name,
	EVENT_TYPES
#undef X
};

struct Event
{
	EventType type = EventType::None;
	bool handled = false;

	#define X(name, fields) struct name##Data { fields };
		EVENT_TYPES
	#undef X

	using EventData = std::variant<
        std::monostate
        #define X(name, fields) , name##Data
            EVENT_TYPES
        #undef X
    >;

	EventData data{};

	template <typename T>
	T& get()
	{
		return std::get<T>(data);
	}
};