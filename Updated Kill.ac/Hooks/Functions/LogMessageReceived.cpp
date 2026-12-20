#include "pch.h"
std::wstring ReadUnityString( UnityString* str ) {
	if ( !str ) return L"";

	int size = Memory::read<std::uint32_t>( ( uintptr_t )str + 0x10 ); // m_size
	if ( size <= 0 || size > 128 ) return L"";

	std::wstring result;
	result.resize( size );

	for ( int i = 0; i < size; i++ ) {
		result[ i ] = Memory::read<wchar_t>( ( uintptr_t )str + 0x14 + i * sizeof( wchar_t ) );
	}

	return result;
}
void extract_steam_url( const char* input, const char** out_ptr, size_t* out_len ) {
	const char* key = "steamcommunity.com/profiles/";
	const char* start = strstr( input, key );
	if ( !start ) {
		*out_ptr = 0;
		*out_len = 0;
		return;
	}

	const char* end = start;
	while ( *end && *end != ' ' && *end != '\'' ) {
		end++;
	}

	*out_ptr = start;
	*out_len = ( size_t )( end - start );
}
int my_stoi( const std::string& str ) {
	if ( str.empty( ) ) {
		throw std::invalid_argument( "Empty string" );
	}

	int result = 0;
	int sign = 1;
	size_t i = 0;

	// Handle optional '+' or '-' sign
	if ( str[ 0 ] == '-' ) {
		sign = -1;
		i = 1;
	}
	else if ( str[ 0 ] == '+' ) {
		i = 1;
	}

	for ( ; i < str.size( ); ++i ) {
		char c = str[ i ];
		if ( c < '0' || c > '9' ) {
			throw std::invalid_argument( "Invalid character in string" );
		}
		result = result * 10 + ( c - '0' );
	}

	return result * sign;
}

double my_stod_manual( const std::string& s ) {
	double result = 0.0;
	bool negative = false;
	size_t i = 0;

	if ( !s.empty( ) && s[ 0 ] == '-' ) {
		negative = true;
		i = 1;
	}

	// Parse integer part
	for ( ; i < s.size( ) && s[ i ] >= '0' && s[ i ] <= '9'; i++ ) {
		result = result * 10.0 + ( s[ i ] - '0' );
	}

	// Parse decimal part if it exists
	if ( i < s.size( ) && s[ i ] == '.' ) {
		i++;
		double place = 0.1;
		for ( ; i < s.size( ) && s[ i ] >= '0' && s[ i ] <= '9'; i++ ) {
			result += ( s[ i ] - '0' ) * place;
			place *= 0.1;
		}
	}

	return negative ? -result : result;
}
void Hooks::Application__LogMessageReceived( uintptr_t instance, UnityString* message, UnityString* stackTrace, LogType::LogType type )
{
#ifndef DEBUG
	auto CurrentThreadId = GetCurrentThreadIdRemake( );
	TidMap_Enter( &GTidMap, CurrentThreadId );
#endif

	//switch (type)
	//{
	//case LogType::LogType::Log:
	//{

	//	//std::string msg = message->read_string(); // uses your Memory::read wrapper
	//	std::string input = message->read_string(); // your UnityString
	//	std::string command_key = _("check_stats ");
	//	std::string url_key = _("steamcommunity.com/profiles/");

	//	size_t cmd_pos = input.find(command_key);
	//	if (cmd_pos != std::string::npos)
	//	{
	//		std::string steamid;

	//		// Try to find URL first
	//		size_t url_pos = input.find(url_key, cmd_pos);
	//		if (url_pos != std::string::npos)
	//		{
	//			size_t id_start = url_pos + url_key.length();
	//			size_t id_end = input.find_first_of(_(" '\""), id_start);
	//			steamid = input.substr(id_start, id_end - id_start);
	//		}
	//		else
	//		{
	//			// Otherwise, take the token after "check_stats "
	//			size_t id_start = cmd_pos + command_key.length();
	//			size_t id_end = input.find_first_of(_(" '\""), id_start);
	//			steamid = input.substr(id_start, id_end - id_start);
	//		}

	//		std::string out;
	//		Core::Assets->SendRequest(out, steamid.c_str());

	//		int kills = 0, deaths = 0;
	//		double kd_ratio = 0.0, playtime_hours = 0.0;

	//		auto parse_number = [&](const std::string& key) -> std::string {
	//			size_t pos = out.find(key);
	//			if (pos == std::string::npos) return _("");
	//			pos += key.size();
	//			size_t end = out.find_first_of(_(",}"), pos);
	//			if (end == std::string::npos) end = out.size();
	//			std::string val = out.substr(pos, end - pos);
	//			val.erase(0, val.find_first_not_of(_(" \n\r\t")));
	//			val.erase(val.find_last_not_of(_(" \n\r\t")) + 1);
	//			return val;
	//			};

	//		// Parse stats
	//		std::string kills_str = parse_number(_("\"kills\":"));
	//		if (!kills_str.empty()) kills = my_stoi(kills_str);

	//		std::string deaths_str = parse_number(_("\"deaths\":"));
	//		if (!deaths_str.empty()) deaths = my_stoi(deaths_str);

	//		std::string kd_str = parse_number(_("\"kd_ratio\":"));
	//		if (!kd_str.empty()) kd_ratio = my_stod_manual(kd_str);

	//		std::string hours_str = parse_number(_("\"playtime_hours\":"));
	//		if (!hours_str.empty()) playtime_hours = my_stod_manual(hours_str);

	//		std::string privacy = parse_number(_("\"privacy\":"));
	//		if (!privacy.empty() && privacy.front() == '"' && privacy.back() == '"')
	//			privacy = privacy.substr(1, privacy.size() - 2);

	//		if (privacy == _("private"))
	//			message->replace(_("<color=#FF0000>Profile is Private!</color>"));
	//		else
	//		{
	//			char buf[256];
	//			sprintf_s(buf, _("kills: %d\ndeaths: %d\nKD: %.2f\nHours: %g"), kills, deaths, kd_ratio, playtime_hours);
	//			message->replace(buf);
	//		}
	//	}

	//	// Optional: modify normal logs
	//	if (message->Contains(_("dev_mode true")))
	//	{
	//		Core::IsDeveloperMode = true;
	//		message->replace(_("<color=#FF0000>Developer Mode Activated!</color>"));
	//	}

	//	if (message->Contains(_("dev_mode false")))
	//	{
	//		Core::IsDeveloperMode = false;
	//		message->replace(_("<color=#FF0000>Developer Mode DeActivated!</color>"));
	//	}
	//	break;
	//}

	//case LogType::LogType::Warning:
	//case LogType::LogType::Error:
	//case LogType::LogType::Assert:
	//case LogType::LogType::Exception:
	//{
	//	// Exception-specific handling
	//	//if (type == LogType::LogType::Exception)
	//	//{
	//	//	//auto test = reinterpret_cast<Component*>(instance)->GetClassName_();
	//	//	//Log("\n test - %s", test);
	//	//	Log("\n stackTrace - %ls : message %ls", stackTrace->m_buffer, message->m_buffer);
	//	//	// Example: modify exception message to prevent red text / crash
	//	//	message->replace(_("Exception Hooked!"));
	//	//}

	//	//// Optionally, convert all errors/exceptions to warnings to prevent disconnect
	//	//type = LogType::LogType::Warning;
	//	break;
	//}
	//}


	auto ret = CallOriginalSafeCached<uintptr_t>( Hooks::Application__LogMessageReceivedhk.OriginalAddress( ), instance, message, stackTrace, ( int )type );

#ifndef DEBUG
	TidMap_Leave( &GTidMap, CurrentThreadId );
#endif
	//g_projectiles.clear();
	return ( void )ret;
}