export module suffer.client.constants;

export import suffer.core.log;

export namespace suffer::client {

inline constexpr suffer::core::LogCategory ClientLogCategory{ .name = "Client" };
inline constexpr suffer::core::LogCategory ClientHostLogCategory{ .name = "ClientHost" };

}
