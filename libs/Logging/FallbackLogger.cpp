#include "stdafx.h"
#include "FallbackLogger.h"

#include "Logging/Logging.h"

#include "core_logging/LoggingRouter.h"

#include "core/rf_assert.h"

#include "rftl/extension/variadic_print.h"
#include "rftl/atomic"
#include "rftl/limits"


namespace RF::logging {
///////////////////////////////////////////////////////////////////////////////

static rftl::atomic<HandlerID> sFallbackHandlerID = kInvalidHandlerID;

///////////////////////////////////////////////////////////////////////////////

void FallbackLogger( LoggingRouter const& router, LogEvent<char8_t> const& event, rftl::format_args const& args )
{
	// C++20 APIs won't take Unicode, hope that ASCII is good enough
	rftl::string_view const legacyFormatString = rftl::string_view( reinterpret_cast<char const*>( event.mTransientMessageFormatString.data() ), event.mTransientMessageFormatString.size() );

	static constexpr size_t kBufSize = 512;
	rftl::array<char, kBufSize> messageBuffer;
	rftl::var_vformat_to( messageBuffer, legacyFormatString, args );
	*messageBuffer.rbegin() = '\0';

	rftl::array<char, kBufSize> outputBuffer;
	size_t bytesParsed = 0;
	rftl::var_snprintf_details( bytesParsed, outputBuffer, "FALLBACK_LOGGER>>[%s] %s", event.mCategoryKey, &messageBuffer[0] );
	*outputBuffer.rbegin() = '\0';

	puts( &outputBuffer[0] );
	static_assert( kBufSize <= static_cast<size_t>( rftl::numeric_limits<int>::max() ), "Unexpected truncation" );
	if( bytesParsed >= static_cast<int>( kBufSize ) )
	{
		puts( "FALLBACK_LOGGER>>TRUNCATED MESSAGE!" );
	}
}



void InsertFallbackLogger()
{
	HandlerDefinition fallbackDef;
	fallbackDef.mSupportedSeverities =
		RF_SEV_ERROR |
		RF_SEV_CRITICAL |
		RF_SEV_MILESTONE |
		RF_SEV_USER_ATTENTION_REQUESTED |
		RF_SEV_UNRECOVERABLE;
	fallbackDef.mUtf8HandlerFunc = FallbackLogger;

	LoggingRouter& router = GetOrCreateGlobalLoggingInstance();
	RF_ASSERT( sFallbackHandlerID == kInvalidHandlerID );
	sFallbackHandlerID = router.RegisterHandler( fallbackDef, kLatestHandlerPriority );
	RF_ASSERT( sFallbackHandlerID != kInvalidHandlerID );
}



void RemoveFallbackLoggerIfPresent()
{
	HandlerID const previousFallbackHandlerID = sFallbackHandlerID.exchange( kInvalidHandlerID, rftl::memory_order::memory_order_acq_rel );
	if( previousFallbackHandlerID != kInvalidHandlerID )
	{
		UnregisterHandler( previousFallbackHandlerID );
	}
}

///////////////////////////////////////////////////////////////////////////////
}
