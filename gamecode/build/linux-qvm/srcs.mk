# RWA: ai_rwa_* is the clean-room RWA bot AI (replaces the id ai_* files)
QA_SRC = \
 g_main $(QADIR)/g_syscalls.asm \
 bg_misc bg_lib bg_pmove bg_slidemove \
 q_math q_shared \
 ai_rwa_main ai_rwa_sense ai_rwa_move ai_rwa_combat ai_rwa_goal ai_rwa_team ai_rwa_chat \
 g_active g_arenas g_bot g_client g_cmds g_combat g_items g_mem g_misc \
 g_mappool g_missile g_mover g_rotation g_rwa_rounds g_rwa_freeze g_rwa_mt g_session g_spawn g_svcmds g_target g_team \
 g_trigger g_unlagged g_utils g_weapon \

CG_SRC = \
 cg_main $(CGDIR)/cg_syscalls.asm \
 cg_consolecmds cg_draw cg_drawtools cg_effects cg_ents cg_event cg_info \
 cg_localents cg_marks cg_players cg_playerstate cg_predict \
 cg_scoreboard cg_servercmds cg_snapshot cg_view cg_weapons cg_unlagged \
 bg_slidemove bg_pmove bg_lib bg_misc \
 q_math q_shared \

# RWA: ui_rwa holds the shared look and layout helpers of the RWA menus,
# RWA: ui_practice the Practice menu
UI_SRC = \
 ui_main $(UIDIR)/ui_syscalls.asm \
 ui_addbots ui_atoms ui_cinematics ui_confirm ui_connect \
 ui_controls2 ui_credits ui_demo2 ui_display ui_dynamicmenu ui_gameinfo \
 ui_ingame ui_ingame_mapvote ui_eom_mapvote ui_loadconfig ui_menu ui_mfield ui_network \
 ui_playermodel ui_players ui_playersettings ui_preferences \
 ui_qmenu ui_removebots ui_serverinfo ui_servers2 ui_setup \
 ui_sound ui_sparena ui_specifyserver ui_splevel ui_sppostgame ui_spskill ui_startserver \
 ui_startserver_bot ui_startserver_botsel ui_startserver_common \
 ui_startserver_custommaps ui_startserver_data ui_startserver_items \
 ui_startserver_map ui_startserver_mapsel ui_startserver_script \
 ui_startserver_server \
 ui_team ui_video ui_rwa ui_practice \
 bg_misc bg_lib \
 q_math q_shared \
