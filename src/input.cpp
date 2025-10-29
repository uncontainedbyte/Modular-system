#include "../input.h"

Event InputManager::toEventType(const SDL_Event& e) {
	if (e.type != SDL_WINDOWEVENT) return Event::None;
	
	switch (e.window.event) {
		case SDL_WINDOWEVENT_SHOWN: return Event::WindowShown;
		case SDL_WINDOWEVENT_HIDDEN: return Event::WindowHidden;
		case SDL_WINDOWEVENT_EXPOSED: return Event::WindowExposed;
		case SDL_WINDOWEVENT_MOVED: return Event::WindowMoved;
		case SDL_WINDOWEVENT_RESIZED: return Event::WindowResized;
		case SDL_WINDOWEVENT_MINIMIZED: return Event::WindowMinimized;
		case SDL_WINDOWEVENT_MAXIMIZED: return Event::WindowMaximized;
		case SDL_WINDOWEVENT_RESTORED: return Event::WindowRestored;
		case SDL_WINDOWEVENT_ENTER: return Event::WindowEnter;
		case SDL_WINDOWEVENT_LEAVE: return Event::WindowLeave;
		case SDL_WINDOWEVENT_FOCUS_GAINED: return Event::WindowFocusGained;
		case SDL_WINDOWEVENT_FOCUS_LOST: return Event::WindowFocusLost;
		case SDL_WINDOWEVENT_CLOSE: return Event::WindowClose;
		default: return Event::None;
	}
}
int toSDLKeyCode(Key key) {
	using K = Key;
	switch (key) {
		case K::A: return SDL_SCANCODE_A;
		case K::B: return SDL_SCANCODE_B;
		case K::C: return SDL_SCANCODE_C;
		case K::D: return SDL_SCANCODE_D;
		case K::E: return SDL_SCANCODE_E;
		case K::F: return SDL_SCANCODE_F;
		case K::G: return SDL_SCANCODE_G;
		case K::H: return SDL_SCANCODE_H;
		case K::I: return SDL_SCANCODE_I;
		case K::J: return SDL_SCANCODE_J;
		case K::K: return SDL_SCANCODE_K;
		case K::L: return SDL_SCANCODE_L;
		case K::M: return SDL_SCANCODE_M;
		case K::N: return SDL_SCANCODE_N;
		case K::O: return SDL_SCANCODE_O;
		case K::P: return SDL_SCANCODE_P;
		case K::Q: return SDL_SCANCODE_Q;
		case K::R: return SDL_SCANCODE_R;
		case K::S: return SDL_SCANCODE_S;
		case K::T: return SDL_SCANCODE_T;
		case K::U: return SDL_SCANCODE_U;
		case K::V: return SDL_SCANCODE_V;
		case K::W: return SDL_SCANCODE_W;
		case K::X: return SDL_SCANCODE_X;
		case K::Y: return SDL_SCANCODE_Y;
		case K::Z: return SDL_SCANCODE_Z;
		
		case K::Num0: return SDL_SCANCODE_0;
		case K::Num1: return SDL_SCANCODE_1;
		case K::Num2: return SDL_SCANCODE_2;
		case K::Num3: return SDL_SCANCODE_3;
		case K::Num4: return SDL_SCANCODE_4;
		case K::Num5: return SDL_SCANCODE_5;
		case K::Num6: return SDL_SCANCODE_6;
		case K::Num7: return SDL_SCANCODE_7;
		case K::Num8: return SDL_SCANCODE_8;
		case K::Num9: return SDL_SCANCODE_9;

		case K::Escape: return SDL_SCANCODE_ESCAPE;
		case K::Enter: return SDL_SCANCODE_RETURN;
		case K::Tab: return SDL_SCANCODE_TAB;
		case K::Backspace: return SDL_SCANCODE_BACKSPACE;
		case K::Space: return SDL_SCANCODE_SPACE;
		
		case K::LShift: return SDL_SCANCODE_LSHIFT;
		case K::RShift: return SDL_SCANCODE_RSHIFT;
		case K::LCtrl: return SDL_SCANCODE_LCTRL;
		case K::RCtrl: return SDL_SCANCODE_RCTRL;
		case K::LAlt: return SDL_SCANCODE_LALT;
		case K::RAlt: return SDL_SCANCODE_RALT;
		
		case K::Up: return SDL_SCANCODE_UP;
		case K::Down: return SDL_SCANCODE_DOWN;
		case K::Left: return SDL_SCANCODE_LEFT;
		case K::Right: return SDL_SCANCODE_RIGHT;
		
		case K::F1: return SDL_SCANCODE_F1;
		case K::F2: return SDL_SCANCODE_F2;
		case K::F3: return SDL_SCANCODE_F3;
		case K::F4: return SDL_SCANCODE_F4;
		case K::F5: return SDL_SCANCODE_F5;
		case K::F6: return SDL_SCANCODE_F6;
		case K::F7: return SDL_SCANCODE_F7;
		case K::F8: return SDL_SCANCODE_F8;
		case K::F9: return SDL_SCANCODE_F9;
		case K::F10: return SDL_SCANCODE_F10;
		case K::F11: return SDL_SCANCODE_F11;
		case K::F12: return SDL_SCANCODE_F12;
		
		case K::Grave: return SDL_SCANCODE_GRAVE;
		case K::Minus: return SDL_SCANCODE_MINUS;
		case K::Equals: return SDL_SCANCODE_EQUALS;
		case K::LBracket: return SDL_SCANCODE_LEFTBRACKET;
		case K::RBracket: return SDL_SCANCODE_RIGHTBRACKET;
		case K::Backslash: return SDL_SCANCODE_BACKSLASH;
		case K::Semicolon: return SDL_SCANCODE_SEMICOLON;
		case K::Apostrophe: return SDL_SCANCODE_APOSTROPHE;
		case K::Comma: return SDL_SCANCODE_COMMA;
		case K::Period: return SDL_SCANCODE_PERIOD;
		case K::Slash: return SDL_SCANCODE_SLASH;
		
		case K::CapsLock: return SDL_SCANCODE_CAPSLOCK;
		
		default: return -1;
	}
}
int toSDLButtonCode(MouseButton btn) {
	switch (btn) {
		case MouseButton::Left:   return SDL_BUTTON_LEFT;
		case MouseButton::Right:  return SDL_BUTTON_RIGHT;
		case MouseButton::Middle: return SDL_BUTTON_MIDDLE;
		case MouseButton::X1:     return SDL_BUTTON_X1;
		case MouseButton::X2:     return SDL_BUTTON_X2;
		default:            return -1;
	}
}
InputManager::InputManager()
	: mouseX_(0), mouseY_(0) {}
InputManager::~InputManager() {}
void InputManager::update() {
	// Store previous states
	keyStatesPrev_ = keyStates_;
	currentEvents_.clear();
	mouseButtonStatesPrev_ = mouseButtonStates_;
	quitRequested_ = false;
	mouseWheel_ = 0;
	
	// Reset pressed/released states
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_QUIT:
				quitRequested_ = true;
				currentEvents_.push_back(Event::Quit);
				break;
			case SDL_WINDOWEVENT:
				currentEvents_.push_back(toEventType(event));
				break;
			case SDL_TEXTINPUT:
				textInput_buffer += event.text.text;
				break;
			case SDL_KEYDOWN:
				if (!event.key.repeat) {
					keyStates_[event.key.keysym.scancode] = true;
				}
				break;
			case SDL_KEYUP:
				keyStates_[event.key.keysym.scancode] = false;
				break;
			case SDL_MOUSEBUTTONDOWN:
				mouseButtonStates_[event.button.button] = true;
				break;
			case SDL_MOUSEBUTTONUP:
				mouseButtonStates_[event.button.button] = false;
				break;
			case SDL_MOUSEMOTION:
				mouseX_ = event.motion.x;
				mouseY_ = event.motion.y;
				break;
			case SDL_MOUSEWHEEL:
				mouseWheel_ = event.wheel.y;
				break;
		}
	}
	
	// Also get current mouse position just in case no motion event triggered
	int x, y;
	SDL_GetMouseState(&x, &y);
	mouseX_ = x;
	mouseY_ = y;
}
/*bool InputManager::isKeyPressed(Key key) const {
	int code = toSDLKeyCode(key);
	auto itNow = keyStates_.find(code);
	auto itPrev = keyStatesPrev_.find(code);
	return itNow != keyStates_.end() && itPrev != keyStatesPrev_.end() &&
		itNow->second && !itPrev->second;
}*/
bool InputManager::isKeyPressed(Key key) const {
	int code = toSDLKeyCode(key);
	bool now = keyStates_.count(code) ? keyStates_.at(code) : false;
	bool prev = keyStatesPrev_.count(code) ? keyStatesPrev_.at(code) : false;
	return now && !prev;
}
bool InputManager::isKeyReleased(Key key) const {
	int code = toSDLKeyCode(key);
	auto itNow = keyStates_.find(code);
	auto itPrev = keyStatesPrev_.find(code);
	return itNow != keyStates_.end() && itPrev != keyStatesPrev_.end() &&
		!itNow->second && itPrev->second;
}
bool InputManager::isKeyDown(Key key) const {
	int code = toSDLKeyCode(key);
	auto it = keyStates_.find(code);
	return it != keyStates_.end() && it->second;
}/*
bool InputManager::isMouseButtonPressed(MouseButton buttn) const {
	int button = toSDLButtonCode(buttn);
	return mouseButtonStates_.at(button) && !mouseButtonStatesPrev_.at(button);
}
bool InputManager::isMouseButtonReleased(MouseButton buttn) const {
	int button = toSDLButtonCode(buttn);
	return !mouseButtonStates_.at(button) && mouseButtonStatesPrev_.at(button);
}
bool InputManager::isMouseButtonDown(MouseButton buttn) const {
	int button = toSDLButtonCode(buttn);
	auto it = mouseButtonStates_.find(button);
	return it != mouseButtonStates_.end() && it->second;
}*/
bool InputManager::isMouseButtonPressed(MouseButton button) const {
	int code = toSDLButtonCode(button);
	bool now = mouseButtonStates_.count(code) ? mouseButtonStates_.at(code) : false;
	bool prev = mouseButtonStatesPrev_.count(code) ? mouseButtonStatesPrev_.at(code) : false;
	return now && !prev;
}

bool InputManager::isMouseButtonReleased(MouseButton button) const {
	int code = toSDLButtonCode(button);
	bool now = mouseButtonStates_.count(code) ? mouseButtonStates_.at(code) : false;
	bool prev = mouseButtonStatesPrev_.count(code) ? mouseButtonStatesPrev_.at(code) : false;
	return !now && prev;
}

bool InputManager::isMouseButtonDown(MouseButton button) const {
	int code = toSDLButtonCode(button);
	auto it = mouseButtonStates_.find(code);
	return it != mouseButtonStates_.end() && it->second;
}
int InputManager::getMouseX() const {
	return mouseX_;
}
int InputManager::getMouseY() const {
	return mouseY_;
}
int InputManager::getMouseWheel() const{
	return mouseWheel_;
}
bool InputManager::Quit() const {
	return quitRequested_;
}
const std::vector<Event>& InputManager::getEvents() const {
	return currentEvents_;
}

void InputManager::setTextInputEnable(bool enable){
	if(enable){
		SDL_StartTextInput();
	}else{
		SDL_StopTextInput();
	}
}
std::string InputManager::getTextInput(bool dontClear){
	std::string tmp = textInput_buffer;
	if(!dontClear){
		textInput_buffer="";
	}
	return tmp;
}





