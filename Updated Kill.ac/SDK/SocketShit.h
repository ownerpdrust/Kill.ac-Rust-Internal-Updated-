#pragma once

class NetworkStream {
public:

};
class Stream {
public:

};
class StreamWriter {
public:
	void ctor(Stream* stream);
	static StreamWriter* New();
	void set_AutoFlush(bool value);
	void WriteLine(const char* string);
	void Close();
};

class StreamReader {
public:
	void ctor(Stream* stream);
	static StreamReader* New();
	void Close();
	UnityString* ReadLine();
};

class TcpClient {
public:
	//System.Net.Sockets
	NetworkStream* GetStream();
	void Connect(const char* ip, int port);
	void ctor();
	static TcpClient* New();
	bool get_Connected();
};