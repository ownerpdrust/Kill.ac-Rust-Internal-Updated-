#include "pch.h"


//Il2CppNew::method_info_t Il2CppNew::il2cpp_klass_t::FindMethodByName(std::string method_name)
//{
//	if (!this->methods())
//		return {};
//
//	if (method_count() <= 0)
//		return {};
//
//	for (int i = 0; i < method_count(); i++)
//	{
//		auto method = GetMethod(i);
//		if (!method.name())
//			continue;
//
//		auto rawName = detail::method_get_name((uintptr_t)&method);
//
//		if (strcmp(method_name.c_str(), rawName) == 0)
//			return method;
//
//		//auto methodname = std::string(rawName);
//		//if (methodname.empty())
//		//	continue;
//
//		////Log("\n methodname - %s", methodname.c_str());
//
//		//if (methodname == method_name)
//		//	return method;
//	}
//
//	return {};
//}

//
//bool Il2CppNew::Init()
//{
//	GameAssembly = (uintptr_t)Memory::ModuleBase("GameAssembly.dll");
//
//
//	//auto domain = Domain::domain_get();
//	//Log("\n domain - 0x%X", domain);
//
//
//	//auto test = domain->FindImageByName("Assembly-CSharp.dll");
//	//Log("\n test - 0x%X", test);
//
//	//auto test2 = test.FindClassByName("BasePlayer", "");
//	//Log("\n test2 - 0x%X", test2);
//
//	//Log("\n kl - %s", test2.GetName());
//
//	//uintptr_t mthd;
//	//detail::class_get_methods((uintptr_t)&test2, &mthd);
//	//Log("\n mthd - 0x%X", mthd);
//	//for (int i = 0; i < test2.method_count; i++)
//	//{
//	//	auto m = test2.GetMethod(i);
//	//	if (m.name)
//	//		Log("\n method[%d] - %s", i, m.GetName().c_str());
//	//}
//
//	//auto test3 = test2.FindMethodByName("ClientUpdateLocalPlayer");
//	//Log("\n test3 - 0x%X", test3);
//	//Log("\n mthd - 0x%X : 0x%X : %s", test3, test3.method_ptr, test3.GetName());
//
//	//auto test1 = domain->FindImageByName("UnityEngine.CoreModule.dll");
//	//Log("\n test1 - 0x%X", test1);
//
//	//auto test21 = test1.FindClassByName("Screen", "UnityEngine");
//	//Log("\n test21 - 0x%X", test21);
//
//	//auto mthd = test21.FindMethodByName("ClientUpdateLocalPlayer");
//	//Log("\n mthd - 0x%X : 0x%X", mthd, mthd.method_ptr);
//
//	return true;
//}