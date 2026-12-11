// Proveniência: CrySystem.dll, CryGame.dll e CryOnline.dll 1.22400.5519.45100,
// IDA Pro 9.4 nos arquivos locais e validação dos RVAs contra o processo DEV20 via x64dbg MCP.
#pragma once

#include <cstdint>
#include <cstddef>

namespace dev20 {

inline constexpr char versao_jogo[] = "1.22400.5519.45100";
inline constexpr std::uint32_t game_image_size = 0x0004D000;
inline constexpr std::uint32_t crysystem_image_size = 0x00D90000;
inline constexpr std::uint32_t crygame_image_size = 0x00F16000;
inline constexpr std::uint32_t cryonline_image_size = 0x00162000;

// SHA-256 dos arquivos do DEV20. RVA refere-se à imagem carregada, nunca VA de runtime.
inline constexpr char game_sha256[] = "5359D542CB587F3F177F8C2EB4C5C0F44A36E93C3D8D90E74426988962102507";
inline constexpr char crysystem_sha256[] = "97E9A829C17B2B2CA11B92424FF643CE9A050D4E1A7687BE990441E1D6E7CC01";
inline constexpr char crygame_sha256[] = "3692C3D0F928B96F9107041EF160D67D5EC7D10CD7CEB91B3BFDF731FF663852";
inline constexpr char cryonline_sha256[] = "21269613210714CE2AADB75A01CA89AE44A525003C7A11435198152864B98704";

namespace crysystem_rva {
inline constexpr std::uintptr_t global_environment = 0x00838B18;
inline constexpr std::uintptr_t iconsole_vtable = 0x00585970;
inline constexpr std::uintptr_t visit_variables = 0x0022AB90;
inline constexpr std::uintptr_t get_cvar = 0x0022B2E0;
inline constexpr std::uintptr_t lookup_command = 0x0022C310;
inline constexpr std::uintptr_t execute_string = 0x0022C480;
inline constexpr std::uintptr_t add_output_print_sink = 0x0022A910;    // IDA 9.4: vetor de sinks em IConsole
inline constexpr std::uintptr_t remove_output_print_sink = 0x0022A970; // IDA 9.4: remove o sink pelo ponteiro
}

namespace iconsole_slot {
inline constexpr std::size_t visit_variables = 14; // IConsole::VisitVariables, vtable + 0x70
inline constexpr std::size_t get_cvar = 23;        // IConsole::GetCVar, vtable + 0xB8
inline constexpr std::size_t lookup_command = 34;   // pesquisa a árvore de comandos, vtable + 0x110
inline constexpr std::size_t execute_string = 35;  // IConsole::ExecuteString, vtable + 0x118
inline constexpr std::size_t add_output_print_sink = 11;    // vtable + 0x58, destino validado em CrySystem.dll
inline constexpr std::size_t remove_output_print_sink = 12; // vtable + 0x60, destino validado em CrySystem.dll
}

inline constexpr std::uintptr_t iconsole_command_tree = 0xC8;
inline constexpr std::uintptr_t rbnode_left = 0x00;
inline constexpr std::uintptr_t rbnode_root = 0x08;
inline constexpr std::uintptr_t rbnode_right = 0x10;
inline constexpr std::uintptr_t rbnode_name = 0x20;
inline constexpr std::uintptr_t rbnode_value = 0x28;
inline constexpr std::uintptr_t rbnode_nil = 0x19;

namespace icvar_slot {
inline constexpr std::size_t get_string = 5; // ICVar::GetString, vtable + 0x28
inline constexpr std::size_t get_flags = 11; // ICVar::GetFlags, vtable + 0x58
inline constexpr std::size_t get_name = 14;  // ICVar::GetName, vtable + 0x70
}

namespace crygame_rva {
inline constexpr std::uintptr_t game_instance = 0x00E00000;
inline constexpr std::uintptr_t admin_handler_vtable = 0x00B91A10;
inline constexpr std::uintptr_t admin_request_vtable = 0x00B919B0;
inline constexpr std::uintptr_t admin_parse = 0x003A6ED0;
inline constexpr std::uintptr_t admin_send = 0x003A8130;
inline constexpr std::uintptr_t admin_failure = 0x003A8100;
inline constexpr std::uintptr_t admin_response = 0x003A8040;
inline constexpr std::uintptr_t admin_error_invoker = 0x003A9EF0;
inline constexpr std::uintptr_t admin_response_invoker = 0x003A9EA0;
}

namespace admin_handler_offset {
inline constexpr std::uintptr_t in_game_object = 0x7C0;
inline constexpr std::uintptr_t request_subobject = 0x30;
inline constexpr std::uintptr_t error_callback = 0x48;
inline constexpr std::uintptr_t error_bound_this = 0x60;
inline constexpr std::uintptr_t error_invoker = 0x68;
inline constexpr std::uintptr_t response_callback = 0x80;
inline constexpr std::uintptr_t response_bound_this = 0x98;
inline constexpr std::uintptr_t response_invoker = 0xA0;
inline constexpr std::uintptr_t required_size = 0xA8;
}

inline constexpr std::uint32_t cvar_flag_cheat = 0x00000002;
inline constexpr std::uintptr_t ssystem_environment_console = 0xC0;

} // namespace dev20
