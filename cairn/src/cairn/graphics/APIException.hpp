#pragma once

#include "cairn/core/Exception.hpp"

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // APIException
    ////////////////////////////////////////////////////////////////////////////////////
    // NOTE: Base exception for all API specific API exceptions
    CAIRN_EXCEPTION(APIException);

    // NOTE: Exception for any APIOperation that may fail
    CAIRN_DERIVE_EXCEPTION(APIOperationFailedException, APIException);

}
