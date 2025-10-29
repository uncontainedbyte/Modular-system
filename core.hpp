#pragma once


#include <vector>
#include <string>





class Module{
	public:
		Module(const std::string& name = "Module"):M__DebugName(name){};
		virtual ~Module() = default;
		
		virtual bool setup(){return 0;};
		virtual bool cleanup(){return 0;};
		virtual void update(float timeStep){};
		
		const std::string& getName() const{ return M__DebugName; }
	private:
		std::string M__DebugName;
};






void CORE_log(const std::string& message);
inline std::vector<Module*> CORE_updateStack;
