#include "pch.h"

TcpClient* TcpClient::New()
{
	uintptr_t klass = il2cpp::FindClass(_("TcpClient"), _("System.Net.Sockets"));

	return (TcpClient*)detail::object_new(klass);
}

StreamWriter* StreamWriter::New()
{
	uintptr_t klass = il2cpp::FindClass(_("StreamWriter"), _("System.IO"));

	return (StreamWriter*)detail::object_new(klass);
}

void StreamWriter::Close()
{
	ILCall(void, void (*)(void*), "StreamWriter", "Close", 0, "System.IO", this);
}

void StreamWriter::WriteLine(const char* string)
{
	ILCall(void, void (*)(void*, UnityString*), "StreamWriter", "WriteLine", 1, "System.IO", this, UnityString::New(string));
}

void StreamWriter::set_AutoFlush(bool value)
{
	ILCall(void, void (*)(void*, bool), "StreamWriter", "set_AutoFlush", 1, "System.IO", this, value);
}

void StreamWriter::ctor(Stream* stream)
{
	ILCall(void, void (*)(void*, Stream*), "StreamWriter", ".ctor", 1, "System.IO", this, stream);
}

UnityString* StreamReader::ReadLine()
{
	ILCall(UnityString*, UnityString*(*)(void*), "StreamReader", "ReadLine", 0, "System.IO", this);
}

void StreamReader::Close()
{
	ILCall(void, void (*)(void*), "StreamReader", "Close", 0, "System.IO", this);
}

StreamReader* StreamReader::New()
{
	uintptr_t klass = il2cpp::FindClass(_("StreamReader"), _("System.IO"));

	return (StreamReader*)detail::object_new(klass);
}

void StreamReader::ctor(Stream* stream)
{
	ILCall(void, void (*)(void*, Stream*), "StreamReader", ".ctor", 1, "System.IO", this, stream);
}

void TcpClient::Connect(const char* ip, int port)
{
	ILCall(void, void (*)(void*, UnityString*, int), "TcpClient", "Connect", 2, "System.Net.Sockets", this, UnityString::New(ip), port);
}

void TcpClient::ctor()
{
	ILCall(void, void (*)(void*), "TcpClient", ".ctor", 0, "System.Net.Sockets", this);
}

NetworkStream* TcpClient::GetStream()
{
	ILCall(NetworkStream*, NetworkStream*(*)(void*), "TcpClient", "GetStream", 0, "System.Net.Sockets", this);
}


bool TcpClient::get_Connected()
{
	if (!Memory::IsValidCheck(this))
		return false;

	using FunctionPointer = bool (*)(void*);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("TcpClient"), _("get_Connected"), 0, _(""), _("System.Net.Sockets"))));

	// Generate function information using the function pointer.
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	//Log("\n hooked");

	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, this);

	unsigned char result = (unsigned char)(aaaaa & 0xFF);

	return result;
}
