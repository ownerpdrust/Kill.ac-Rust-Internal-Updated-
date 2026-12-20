//====== Copyright � 1996-2008, Valve Corporation, All rights reserved. =======
//
// Purpose: Main interface for loading and accessing Steamworks API's from the 
//			Steam client.
//			For most uses, this code is wrapped inside of SteamAPI_Init()
//=============================================================================

#ifndef ISTEAMCLIENT_H
#define ISTEAMCLIENT_H
#ifdef _WIN32
#pragma once
#endif

#include "steamTypes.h"
#include "steamClientPublic.h"

// function prototype
#if defined( POSIX )
#define __cdecl
#endif
extern "C" typedef void(__cdecl* SteamAPIWarningMessageHook_t)(int, const char*);

// interface predec
class ISteamUser;
class ISteamGameServer;
class ISteamFriends;
class ISteamUtils;
class ISteamMatchmaking;
class ISteamContentServer;
class ISteamMasterServerUpdater;
class ISteamMatchmakingServers;
class ISteamUserStats;
class ISteamApps;
class ISteamNetworking;
class ISteamRemoteStorage;
class ISteamGameServerStats;

// interface predec
class ISteamScreenshots;
class ISteamMusic;
class ISteamMusicRemote;
class ISteamPS3OverlayRender;

class ISteamUnifiedMessages;
class ISteamController;
class ISteamUGC;
class ISteamAppList;
class ISteamHTMLSurface;
class ISteamInventory;
class ISteamGameSearch;

extern "C" typedef void(__cdecl* SteamAPIWarningMessageHook_t)(int, const char*);
extern "C" typedef void(*SteamAPI_PostAPIResultInProcess_t)(SteamAPICall_t callHandle, void*, uint32 unCallbackSize, int iCallbackNum);
extern "C" typedef int64_t(*SteamAPI_CheckCallbackRegistered_t)(int iCallbackNum);

#pragma pack( push, 1 )

enum ESteamIPType
{
	k_ESteamIPTypeIPv4 = 0,
	k_ESteamIPTypeIPv6 = 1,
};
// Handle to a HTTP Request handle
typedef uint64 HTTPRequestHandle;
#define INVALID_HTTPREQUEST_HANDLE 0

typedef uint64 HTTPCookieContainerHandle;
#define INVALID_HTTPCOOKIE_HANDLE 0
enum EHTTPMethod
{
	k_EHTTPMethodInvalid = 0,
	k_EHTTPMethodGET,
	k_EHTTPMethodHEAD,
	k_EHTTPMethodPOST,
	k_EHTTPMethodPUT,
	k_EHTTPMethodDELETE,
	k_EHTTPMethodOPTIONS,

	// The remaining HTTP methods are not yet supported, per rfc2616 section 5.1.1 only GET and HEAD
	// are required for a compliant general purpose server.  We'll likely add more as we find uses
	// for them.

	// k_EHTTPMethodTRACE,
	// k_EHTTPMethodCONNECT
};


class ISteamHTTP
{
public:
	// Initializes a new HTTP request, returning a handle to use in further operations on it.
	// Requires the method (GET or POST) and the absolute URL for the request.  Both http and https
	// are supported, so this string must start with http:// or https:// and should look like
	// http://store.steampowered.com/app/250/ or such.
	virtual HTTPRequestHandle CreateHTTPRequest(EHTTPMethod eHTTPRequestMethod,
		const char* pchAbsoluteURL) = 0;

	// Set a context value for the request, which will be returned in the HTTPRequestCompleted_t
	// callback after sending the request.  This is just so the caller can easily keep track of
	// which callbacks go with which request data.
	virtual bool SetHTTPRequestContextValue(HTTPRequestHandle hRequest, uint64 ulContextValue) = 0;

	// Set a timeout in seconds for the HTTP request, must be called prior to sending the request.
	// Default timeout is 60 seconds if you don't call this.  Returns false if the handle is
	// invalid, or the request has already been sent.
	virtual bool SetHTTPRequestNetworkActivityTimeout(HTTPRequestHandle hRequest,
		uint32            unTimeoutSeconds) = 0;

	// Set a request header value for the request, must be called prior to sending the request. Will
	// return false if the handle is invalid or the request is already sent.
	virtual bool SetHTTPRequestHeaderValue(HTTPRequestHandle hRequest, const char* pchHeaderName,
		const char* pchHeaderValue) = 0;

	// Set a GET or POST parameter value on the request, which is set will depend on the EHTTPMethod
	// specified when creating the request.  Must be called prior to sending the request.  Will
	// return false if the handle is invalid or the request is already sent.
	virtual bool SetHTTPRequestGetOrPostParameter(HTTPRequestHandle hRequest,
		const char* pchParamName,
		const char* pchParamValue) = 0;

	// Sends the HTTP request, will return false on a bad handle, otherwise use SteamCallHandle to
	// wait on asynchronous response via callback.
	//
	// Note: If the user is in offline mode in Steam, then this will add a only-if-cached
	// cache-control header and only do a local cache lookup rather than sending any actual remote
	// request.
	virtual bool SendHTTPRequest(HTTPRequestHandle hRequest, SteamAPICall_t* pCallHandle) = 0;

	// Sends the HTTP request, will return false on a bad handle, otherwise use SteamCallHandle to
	// wait on asynchronous response via callback for completion, and listen for
	// HTTPRequestHeadersReceived_t and HTTPRequestDataReceived_t callbacks while streaming.
	virtual bool SendHTTPRequestAndStreamResponse(HTTPRequestHandle hRequest,
		SteamAPICall_t* pCallHandle) = 0;

	// Defers a request you have sent, the actual HTTP client code may have many requests queued,
	// and this will move the specified request to the tail of the queue.  Returns false on invalid
	// handle, or if the request is not yet sent.
	virtual bool DeferHTTPRequest(HTTPRequestHandle hRequest) = 0;

	// Prioritizes a request you have sent, the actual HTTP client code may have many requests
	// queued, and this will move the specified request to the head of the queue.  Returns false on
	// invalid handle, or if the request is not yet sent.
	virtual bool PrioritizeHTTPRequest(HTTPRequestHandle hRequest) = 0;

	// Checks if a response header is present in a HTTP response given a handle from
	// HTTPRequestCompleted_t, also returns the size of the header value if present so the caller
	// and allocate a correctly sized buffer for GetHTTPResponseHeaderValue.
	virtual bool GetHTTPResponseHeaderSize(HTTPRequestHandle hRequest, const char* pchHeaderName,
		uint32* unResponseHeaderSize) = 0;

	// Gets header values from a HTTP response given a handle from HTTPRequestCompleted_t, will
	// return false if the header is not present or if your buffer is too small to contain it's
	// value.  You should first call BGetHTTPResponseHeaderSize to check for the presence of the
	// header and to find out the size buffer needed.
	virtual bool GetHTTPResponseHeaderValue(HTTPRequestHandle hRequest, const char* pchHeaderName,
		uint8* pHeaderValueBuffer, uint32 unBufferSize) = 0;

	// Gets the size of the body data from a HTTP response given a handle from
	// HTTPRequestCompleted_t, will return false if the handle is invalid.
	virtual bool GetHTTPResponseBodySize(HTTPRequestHandle hRequest, uint32* unBodySize) = 0;

	// Gets the body data from a HTTP response given a handle from HTTPRequestCompleted_t, will
	// return false if the handle is invalid or is to a streaming response, or if the provided
	// buffer is not the correct size.  Use BGetHTTPResponseBodySize first to find out the correct
	// buffer size to use.
	virtual bool GetHTTPResponseBodyData(HTTPRequestHandle hRequest, uint8* pBodyDataBuffer,
		uint32 unBufferSize) = 0;

	// Gets the body data from a streaming HTTP response given a handle from
	// HTTPRequestDataReceived_t. Will return false if the handle is invalid or is to a
	// non-streaming response (meaning it wasn't sent with SendHTTPRequestAndStreamResponse), or if
	// the buffer size and offset do not match the size and offset sent in
	// HTTPRequestDataReceived_t.
	virtual bool GetHTTPStreamingResponseBodyData(HTTPRequestHandle hRequest, uint32 cOffset,
		uint8* pBodyDataBuffer, uint32 unBufferSize) = 0;

	// Releases an HTTP response handle, should always be called to free resources after receiving a
	// HTTPRequestCompleted_t callback and finishing using the response.
	virtual bool ReleaseHTTPRequest(HTTPRequestHandle hRequest) = 0;

	// Gets progress on downloading the body for the request.  This will be zero unless a response
	// header has already been received which included a content-length field.  For responses that
	// contain no content-length it will report zero for the duration of the request as the size is
	// unknown until the connection closes.
	virtual bool GetHTTPDownloadProgressPct(HTTPRequestHandle hRequest, float* pflPercentOut) = 0;

	// Sets the body for an HTTP Post request.  Will fail and return false on a GET request, and
	// will fail if POST params have already been set for the request.  Setting this raw body makes
	// it the only contents for the post, the pchContentType parameter will set the content-type
	// header for the request so the server may know how to interpret the body.
	virtual bool SetHTTPRequestRawPostBody(HTTPRequestHandle hRequest, const char* pchContentType,
		uint8* pubBody, uint32 unBodyLen) = 0;

	// Creates a cookie container handle which you must later free with ReleaseCookieContainer(). If
	// bAllowResponsesToModify=true than any response to your requests using this cookie container
	// may add new cookies which may be transmitted with future requests.  If
	// bAllowResponsesToModify=false than only cookies you explicitly set will be sent.  This API is
	// just for during process lifetime, after steam restarts no cookies are persisted and you have
	// no way to access the cookie container across repeat executions of your process.
	virtual HTTPCookieContainerHandle CreateCookieContainer(bool bAllowResponsesToModify) = 0;

	// Release a cookie container you are finished using, freeing it's memory
	virtual bool ReleaseCookieContainer(HTTPCookieContainerHandle hCookieContainer) = 0;

	// Adds a cookie to the specified cookie container that will be used with future requests.
	virtual bool SetCookie(HTTPCookieContainerHandle hCookieContainer, const char* pchHost,
		const char* pchUrl, const char* pchCookie) = 0;

	// Set the cookie container to use for a HTTP request
	virtual bool SetHTTPRequestCookieContainer(HTTPRequestHandle         hRequest,
		HTTPCookieContainerHandle hCookieContainer) = 0;

	// Set the extra user agent info for a request, this doesn't clobber the normal user agent, it
	// just adds the extra info on the end
	virtual bool SetHTTPRequestUserAgentInfo(HTTPRequestHandle hRequest,
		const char* pchUserAgentInfo) = 0;

	// Set that https request should require verified SSL certificate via machines certificate trust
	// store
	virtual bool SetHTTPRequestRequiresVerifiedCertificate(HTTPRequestHandle hRequest,
		bool bRequireVerifiedCertificate) = 0;

	// Set an absolute timeout on the HTTP request, this is just a total time timeout different than
	// the network activity timeout which can bump everytime we get more data
	virtual bool SetHTTPRequestAbsoluteTimeoutMS(HTTPRequestHandle hRequest,
		uint32            unMilliseconds) = 0;

	// Check if the reason the request failed was because we timed it out (rather than some harder
	// failure)
	virtual bool GetHTTPRequestWasTimedOut(HTTPRequestHandle hRequest, bool* pbWasTimedOut) = 0;
};
struct SteamIPAddress_t
{
	union {

		uint32_t			m_unIPv4;		// Host order
		uint8_t			m_rgubIPv6[16];		// Network order! Same as inaddr_in6.  (0011:2233:4455:6677:8899:aabb:ccdd:eeff)

		// Internal use only
		uint64_t			m_ipv6Qword[2];	// big endian
	};

	ESteamIPType m_eType;

	bool IsSet() const
	{
		if (k_ESteamIPTypeIPv4 == m_eType)
		{
			return m_unIPv4 != 0;
		}
		else
		{
			return m_ipv6Qword[0] != 0 || m_ipv6Qword[1] != 0;
		}
	}

	static SteamIPAddress_t IPv4Any()
	{
		SteamIPAddress_t ipOut;
		ipOut.m_eType = k_ESteamIPTypeIPv4;
		ipOut.m_unIPv4 = 0;

		return ipOut;
	}

	static SteamIPAddress_t IPv6Any()
	{
		SteamIPAddress_t ipOut;
		ipOut.m_eType = k_ESteamIPTypeIPv6;
		ipOut.m_ipv6Qword[0] = 0;
		ipOut.m_ipv6Qword[1] = 0;

		return ipOut;
	}

	static SteamIPAddress_t IPv4Loopback()
	{
		SteamIPAddress_t ipOut;
		ipOut.m_eType = k_ESteamIPTypeIPv4;
		ipOut.m_unIPv4 = 0x7f000001;

		return ipOut;
	}

	static SteamIPAddress_t IPv6Loopback()
	{
		SteamIPAddress_t ipOut;
		ipOut.m_eType = k_ESteamIPTypeIPv6;
		ipOut.m_ipv6Qword[0] = 0;
		ipOut.m_ipv6Qword[1] = 0;
		ipOut.m_rgubIPv6[15] = 1;

		return ipOut;
	}
};

#pragma pack( pop )

//-----------------------------------------------------------------------------
// Purpose: Interface to creating a new steam instance, or to
//			connect to an existing steam instance, whether it's in a
//			different process or is local.
//
//			For most scenarios this is all handled automatically via SteamAPI_Init().
//			You'll only need to use these interfaces if you have a more complex versioning scheme,
//			where you want to get different versions of the same interface in different dll's in your project.
//-----------------------------------------------------------------------------
class ISteamClient
{
public:

	// Creates a communication pipe to the Steam client
	virtual HSteamPipe CreateSteamPipe() = 0;

	// Releases a previously created communications pipe
	virtual bool BReleaseSteamPipe(HSteamPipe hSteamPipe) = 0;

	// connects to an existing global user, failing if none exists
	// used by the game to coordinate with the steamUI
	virtual HSteamUser ConnectToGlobalUser(HSteamPipe hSteamPipe) = 0;

	// used by game servers, create a steam user that won't be shared with anyone else
	virtual HSteamUser CreateLocalUser(HSteamPipe* phSteamPipe, EAccountType eAccountType) = 0;

	// removes an allocated user
	virtual void ReleaseUser(HSteamPipe hSteamPipe, HSteamUser hUser) = 0;

	// retrieves the ISteamUser interface associated with the handle
	virtual ISteamUser* GetISteamUser(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// retrieves the ISteamGameServer interface associated with the handle
	virtual ISteamGameServer* GetISteamGameServer(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// set the local IP and Port to bind to
	// this must be set before CreateLocalUser()
	virtual void SetLocalIPBinding(uint32 unIP, uint16 usPort) = 0;

	// returns the ISteamFriends interface
	virtual ISteamFriends* GetISteamFriends(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns the ISteamUtils interface
	virtual ISteamUtils* GetISteamUtils(HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns the ISteamMatchmaking interface
	virtual ISteamMatchmaking* GetISteamMatchmaking(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns the ISteamMatchmakingServers interface
	virtual ISteamMatchmakingServers* GetISteamMatchmakingServers(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns the a generic interface
	virtual void* GetISteamGenericInterface(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns the ISteamUserStats interface
	virtual ISteamUserStats* GetISteamUserStats(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns the ISteamGameServerStats interface
	virtual ISteamGameServerStats* GetISteamGameServerStats(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns apps interface
	virtual ISteamApps* GetISteamApps(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// networking
	virtual ISteamNetworking* GetISteamNetworking(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// remote storage
	virtual ISteamRemoteStorage* GetISteamRemoteStorage(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// user screenshots
	virtual ISteamScreenshots* GetISteamScreenshots(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// this needs to be called every frame to process matchmaking results
	// redundant if you're already calling SteamAPI_RunCallbacks()
	virtual void RunFrame() = 0;

	// returns the number of IPC calls made since the last time this function was called
	// Used for perf debugging so you can understand how many IPC calls your game makes per frame
	// Every IPC call is at minimum a thread context switch if not a process one so you want to rate
	// control how often you do them.
	virtual uint32 GetIPCCallCount() = 0;

	// API warning handling
	// 'int' is the severity; 0 for msg, 1 for warning
	// 'const char *' is the text of the message
	// callbacks will occur directly after the API function is called that generated the warning or message
	virtual void SetWarningMessageHook(SteamAPIWarningMessageHook_t pFunction) = 0;

	// Trigger global shutdown for the DLL
	virtual bool BShutdownIfAllPipesClosed() = 0;

	// Expose HTTP interface
	virtual ISteamHTTP* GetISteamHTTP(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// Exposes the ISteamUnifiedMessages interface
	virtual ISteamUnifiedMessages* GetISteamUnifiedMessages(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// Exposes the ISteamController interface
	virtual ISteamController* GetISteamController(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// Exposes the ISteamUGC interface
	virtual ISteamUGC* GetISteamUGC(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// returns app list interface, only available on specially registered apps
	virtual ISteamAppList* GetISteamAppList(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// Music Player
	virtual ISteamMusic* GetISteamMusic(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// Music Player Remote
	virtual ISteamMusicRemote* GetISteamMusicRemote(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// html page display
	virtual ISteamHTMLSurface* GetISteamHTMLSurface(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;

	// Helper functions for internal Steam usage
	virtual void Set_SteamAPI_CPostAPIResultInProcess(void(*)(SteamAPICall_t callHandle, void*, uint32 unCallbackSize, int iCallbackNum)) = 0;
	virtual void Remove_SteamAPI_CPostAPIResultInProcess(void(*)(SteamAPICall_t callHandle, void*, uint32 unCallbackSize, int iCallbackNum)) = 0;
	virtual void Set_SteamAPI_CCheckCallbackRegisteredInProcess(unsigned int(*)(int iCallbackNum)) = 0;

	// inventory
	virtual ISteamInventory* GetISteamInventory(HSteamUser hSteamuser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;
};
#define STEAMCLIENT_INTERFACE_VERSION		"SteamClient017"

//-----------------------------------------------------------------------------
// Purpose: Base values for callback identifiers, each callback must
//			have a unique ID.
//-----------------------------------------------------------------------------
enum { k_iSteamUserCallbacks = 100 };
enum { k_iSteamGameServerCallbacks = 200 };
enum { k_iSteamFriendsCallbacks = 300 };
enum { k_iSteamBillingCallbacks = 400 };
enum { k_iSteamMatchmakingCallbacks = 500 };
enum { k_iSteamContentServerCallbacks = 600 };
enum { k_iSteamUtilsCallbacks = 700 };
enum { k_iClientFriendsCallbacks = 800 };
enum { k_iClientUserCallbacks = 900 };
enum { k_iSteamAppsCallbacks = 1000 };
enum { k_iSteamUserStatsCallbacks = 1100 };
enum { k_iSteamNetworkingCallbacks = 1200 };
enum { k_iClientRemoteStorageCallbacks = 1300 };
enum { k_iSteamUserItemsCallbacks = 1400 };
enum { k_iSteamGameServerItemsCallbacks = 1500 };
enum { k_iClientUtilsCallbacks = 1600 };
enum { k_iSteamGameCoordinatorCallbacks = 1700 };
enum { k_iSteamGameServerStatsCallbacks = 1800 };
enum { k_iSteam2AsyncCallbacks = 1900 };
enum { k_iSteamGameStatsCallbacks = 2000 };
enum { k_iClientHTTPCallbacks = 2100 };

#endif // ISTEAMCLIENT_H