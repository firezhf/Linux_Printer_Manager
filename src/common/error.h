#pragma once
#include <string>
namespace lpm {
enum class ErrorCode { None, Unknown, Canceled, PermissionDenied, NotFound, InvalidArgument, BackendError };
struct Error { ErrorCode code{ErrorCode::None}; std::string message; explicit operator bool() const { return code != ErrorCode::None; } };
}
