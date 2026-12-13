/* Straight-line functions with calls and guards (batch gen_ci): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[4]; } Stk4;
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
int ADXPD_EntryMono(int, int, int, int);
void ADXPD_Start(int);
int ADXSTM_Tell(int);
void ADXT_GetTime(int, int, int);
int gdrom_load_indexed_file_with_retry(int, int);
int model_header_rebind_group_textures(int, int);
void resource_scene_bank_dispatch(int);
int anim_channels_update_playback(int);
int anim_apply_root_motion_delta(int);
void object_system_reset_all(void);
int object_create_with_initializer(int, int, int);
void ranking_panel_setup_boss_roster(void);
void ranking_panel_restore_cpu_choices(void);
void stage_intro_sequence_tick(void);
void camera_all_slots_apply_request(int);
void screen_fade_in_start(int, int, int);
void screen_fade_out_start(int, int, int);
void key_config_menu_tick(int);
void player_voice_play(int, int);
int player_sfx_play_footstep_variant(int, int);
void adxt_stream_play_track(int, int, int, int);
void audio_reset_playback_state(void);
void player_slot_draw_please_wait(int);
void player_slot_draw_coin_status(int);
void player_set_present_mask(int);
void player_init_present_slots(void);
extern void actor_hit_compute_launch_velocity(void *);
void vib_stop_all_ports(void);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void difficulty_rank_step_plus_four(void);
void ai_substate_clear(void);
void script_skip_nested_branch(void);
void stage_item_pattern_animation(int, int);
int effect_launch_configured_projectile(int, int, int, int);
void collision_debug_apply_effect_target(int);
void collision_debug_apply_variant_target(int, int);
void render_scene_pass_cycle_with_hooks(void);
void render_refresh_background_geometry(int, int, int);
void matrix_transform_point_xyz(int, int);
void matrix_copy_or_load(int, int);
void matrix_compose_packed_columns(int);
int matrix_pop_and_reload(int);
int matrix_push_and_load(int);
void render_prepare_projected_basis(void);
void render_prepare_context_projected_basis(void);
int model_mesh_draw_and_pop(int);
int model_mesh_draw_alpha_and_pop(int);
int matrix_push_saved_view_context(void);
int nlsnd_g2_write_u32(int, int);
int nlsnd_g2_read_u32(int);
int serial_write_free_count(void);
int access_session_dispatch_command(int, int, int);
void net_udp_release_endpoint_slot(int);
int runtime_sprintf(char *, const char *, ...);
int access_debug_trace_noop(void);
int net_channel_dispatch_close(int);
int net_service_submit_and_wait(int, int);
int net_service_return_unsupported(void);
int net_ipv4_listener_open(int, int, int, int);
int modem_link_irq_lock(void);
void modem_link_irq_restore(int);
int access_mp_free(int);
int access_tcp_set_sockopt(int, int, int, int);
void shinobi_initialize_bus_registers(void);
int kamui_mem_copy(int, int, int);
extern void modem_dte_set_status(void *);
int shinobi_cache_init_p2(int);
int shinobi_int_init(int, int);
void store_queue_mmu_init(void);
int pd_vms_lcd_blt_flip_v(int, int);
int pd_vms_lcd_blt_flip_hv(int, int);
int pd_vms_lcd_blt_asm(int, int);
int adxf_purge_all(void);
void modem_dp_set_sync_mode(void);
int modem_scc_modem_status(int);
void middleware_mw_rna_err_call_func(int, ...);
int kamui_copy_to_vram(int, int, int);
extern void modem_send_message(void *);
void modem_send_message_current_mode(int);
int modem_tci_speed_to_bps(int);
void modem_cmd_resp_to_host(int);
int modem_get_ois(void);
void modem_fallback(void);
void modem_write_codeword_to_tm(int);
void modem_check_codeword_size(int);
void modem_coder_octet_alignment(void);
extern void _builtin_ftrv(float *, float *);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_st_ext(float (*)[4]);
extern int _builtin_tas(char *);
extern void buFbrDestroyServer(void *);
int kdRecvFrame(void);
int kmtex_ConfirmSmallVQ(int);
int kmyFreeArea(int);
void kmyFreeSmallVQArea(int, int);
int kmyGetBGPlaneBase(int, int);
int kmySetSkipCount(int, int);
int memcpy(int, int, int);
int memset(int, int, int);
void mpdrv_dpf(int, ...);
int mpdrv_set_allstatreq_ns(int);
int mpdrv_set_arctrl_ns(int, int);
int mpdrv_set_bread(int a4, int a5, int a6, int a7, int a8);
int mpdrv_set_dkill_ns(int);
int mpdrv_set_dreq_ns(int);
int mpdrv_set_dreset_ns(int);
int mpdrv_set_end_ns(void);
int mpdrv_set_ft4ctrl_ns(int, int);
int mpdrv_set_getcond_ns(int, int);
int mpdrv_set_getlerr(int a4, int a5, int a6, int a7, int a8);
int mpdrv_set_getminfo_ns(int, int, int);
int mpdrv_set_setcond_ns(int, int, int, int);
int mpdrv_set_transagain_ns(int);
int syBtFntGetFontAddr(int, int);
int syBtFntGetGaijAddr(int, int);
int syBtFntGetIconAddr(int, int);
extern void * syCfgGetIDAddress(void);
int syChainAddHandler(int, int, int, int);
int syRtcGetAndCheckCount(int);
int syRtcGetCountForce(void);
int syTmrInit(void);
int vmsfs_c_getstate(int);
int vmsfs_fgetinfo(int, int, int);
int vmsfs_findfirst_ex(int, int, int);
int vmsfs_findnext_ex(int, int, int);
int vmsfs_fopen(int, int, int);
void actor_set_bank2_anim3_footstep(int a4);
void stage_item_idle_animate_mode(int a4);
void effect_damage_flash_set_part(int a4, int a5);
void effect_spawn_path_tracking_shot(int a4, int a5, int a6, int a7);
int object_life_expired_check(int a4);
void collision_debug_apply_target(int a4);
void texture_surfaces_init(int a4, int a5);
int render_palette_store_entries(int a4, int a5, int a6);
int matrix_store_paired_bank(int a4);
void matrix_rotate_x_axis(int a4);
void matrix_scale_columns_vector(int a4);
void matrix_transpose_current_bank(void);
void render_light_dispatch_context_scaled(int a4, float f4);
void render_light_dispatch_projected(int a4);
int nlsnd_wait_arm_ack_set(void);
int net_dns_skip_name(int a4);
int net_service_write_param(int a4);
int net_service_attach_channel(int a4);
int network_link_scratch_release(int a4);
void network_pp_set_timer(int a4, int a5);
int modem_link_query_ready(int a4);
int access_udp_init(void);
int stream_free_ring_buffer(int a4);
int net_buffer_create_from_copy(int a4, int a5);
int kmFreeTexture(int a4);
int kdSetBlockRead(int a4, int a5, int a6, int a7, int a8);
int kdSetGetLastError(int a4, int a5, int a6, int a7, int a8);
int pd_vms_lcd_blt_flip_h(int a4, int a5);
void ADXAMP_Destroy(int a4);
void SJ_SplitChunk(int a4, int a5, int a6, int a7);
int kmySetBGPlane(int a4);
int kmyiInitializeNativeBuffer(int a4, int a5, int a6, int a7);
int kmiFLWCTRLFindTailQueue(void);
int kmiFLWCTRLFindTopQueue(void);
void modem_scc_set_md_ier(int a4, int a5);
void modem_scc_delta_msr(int a4);
int mpdrv_set_dreq(int a4);
int mpdrv_set_getcond(int a4, int a5);
int mpdrv_set_dkill(int a4);
int mpdrv_set_getminfo(int a4, int a5, int a6);
int mpdrv_set_allstatreq(int a4);
int mpdrv_set_dreset(int a4);
int mpdrv_set_ft4ctrl(int a4, int a5);
int mpdrv_set_arctrl(int a4, int a5);
int mpdrv_set_transagain(int a4);
int mpdrv_set_setcond(int a4, int a5, int a6, int a7);
int mpdrv_set_end(void);
void ADXB_EvokeExpandMono(int a4, int a5);
int modem_at_hex_digit(int a4);
void modem_add_bis_secur(int a4);
void modem_send_bps_message(int a4);
extern void buFbrExit(void);
void modem_set_sync_mode(void);
void text_entry_cursor_move_home(void);
int resource_load_asset_to_buffer(int a4, int a5);
int resource_load_asset_to_scratch_a(int a4);
int resource_load_asset_to_scratch_b(int a4);
int resource_load_asset_to_buffer_alt(int a4, int a5);
void resource_rebind_bank_by_id(int a4);
void round_elapsed_frames_tick(void);
void round_reset_players_from_mask(void);
int ranking_panel_setup_versus_roster(void);
void stage_camera_slots_set_stage(int a4);
int vec3_transform_point_by_matrix(int a4, int a5, int a6);
int key_config_menu_create(void);
void scene_reset_render_and_audio(void);
void adxt_play_nonzero_track(int a4, int a5, int a6, int a7);
void player_slot_draw_join_prompt(int a4);
void debug_menu_open(void);
void debug_menu_page3_update(void);
void collision_region_pool_init(void);
void actor_hop_anim_start(int a4);
void actor_bound_shake_init(int a4);
void actor_start_reaction_height_offset(int a4);
void actor_anim_group1_0(int a4);
void actor_anim_group1_2(int a4);
void actor_anim_group1_3(int a4);
void actor_anim_group1_6(int a4);
int actor_hop_default_anim5_start(int a4);
int actor_hop_default_anim7_start(int a4);
int actor_hop_default_anim6_start(int a4);
void actor_backflip_land_tick(int a4);
int actor_track_default_anim3_start(int a4);
int actor_track_default_anim2_start(int a4);
void actor_start_pair_action_four(int a4);
void actor_start_pair_action_two(int a4);
void actor_start_pair_action_zero(int a4);
void actor_start_pair_action_eleven(int a4);
void actor_start_pair_action_eight(int a4);
void actor_advance_after_anim(int a4);
void actor_advance_after_anim_or_tick(int a4);
void actor_stomp_start_anim0(int a4);
void actor_stomp_start_anim3(int a4);
void actor_stomp_start_anim2(int a4);
void actor_stomp_start_anim8(int a4);
void actor_stomp_start_anim9(int a4);
void actor_anim3_group_one_start(int a4);
void actor_anim7_group_one_start(int a4);
void actor_start_paired_animation_two(int a4);
void actor_start_paired_animation_five(int a4);
void actor_partner_fall_finish(int a4);
void actor_set_kind_anim_pair_two(int a4);
void actor_set_kind_anim_pair_three(int a4);
void actor_set_kind_anim_pair_four(int a4);
int actor_mirror_group_one_anim_two(int a4);
int actor_mirror_group_one_anim_three(int a4);
void actor_play_paired_clip_zero(int a4);
void actor_play_paired_clip_two(int a4);
void actor_play_paired_clip_three(int a4);
void actor_start_anim1_9(int a4);
int player_validate_living_target(int a4, int a5);
int boss_opponent_slot_is_targetable(int a4, int a5);
void actor_heading_group_one_anim_two(int a4);
void actor_heading_group_one_anim_three(int a4);
void actor_set_bank1_anim0_pair(int a4);
void actor_set_bank1_anim3_pair(int a4);
void actor_set_bank1_anim2_pair(int a4);
void actor_set_bank1_anim6_pair(int a4);
void script_skip_then_commit_cursor(void);
void actor_reset_part_flags(int a4);
int stage_find_fallen_player_index(void);
void item_return_spin_up_tick(int a4);
int stage_six_slot_group_empty(int a4);
void option_menu_backdrop_spawn(int a4);
void sound_test_bank_labels_spawn(int a4);
void sound_test_track_menu_create(int a4);
void sound_test_turntable_create(int a4);
void sound_test_music_player_create(int a4);
void sound_test_cursor_label_create(int a4);
void menu_ring_stage_marker_spawn(int a4);
void menu_ring_marker_cursor_spawn(int a4);
void menu_ring_excess_counter_spawn(int a4);
void menu_ring_row_legend_spawn(int a4);
void menu_ring_stage_panel_spawn(int a4);
void menu_ring_editor_spawn(int a4);
void effect_spawn_owner_puff(int a4);
void effect_spawn_owner_puff_single(int a4);
void ui_owner_pulse_create(int a4);
void ui_banner_create(int a4);
void effect_spawn_camera_offset_follower(int a4);
void effect_launched_beam_advance_phase(int a4);
void effect_transform_point_in_player_frame(int a4, int a5, int a6);
int effect_overlay_owner_has_trigger_action(int a4);
int ui_spawn_idle_overlay(void);
int nlsnd_consume_irq_status(void);
void format_selector_set_mode_byte(int a4, int a5);
int nlsnd_g2_dma_get_status(int a4);
extern int tcp_disp_cmd_411c_handler(int);
int access_session_request_open(int a4);
int network_descriptor_index_by_id(int a4);
int network_descriptor_index_by_handle(int a4);
int tcp_disp_cmd_4119_handler(int a4);
void net_udp_close_endpoint(int a4);
void request_ring_init(int a4);
int network_channel_get_open_slot(int a4);
int net_fragment_assembly_alloc(void);
int net_fragment_node_alloc(void);
int net_buffer_acquire_reset(int a4);
int net_buffer_prepend_space(int a4, int a5);
void syRtcExecServer(void);
int syRtcInit(void);
void pdVmsLcdBlt(int a4, int a5, int a6);
void syHwInit(void);
int buFindFirstFileEx(int a4, int a5, int a6);
int buOpenFile(int a4, int a5, int a6);
int buFindNextFileEx(int a4, int a5, int a6);
int buGetFileInfo(int a4, int a5, int a6);
extern int syCfgGetBroadcastType(void *);
extern int syCfgGetCountryCode(void *);
extern int syCfgGetDefaultLanguage(void *);
int syBtFntGetAddr(int a4, int a5);
int ADXT_GetTimeReal(int a4);
int kmSetPaletteData(int a4);
int vmsfs_unmount(int a4);
int ADXSTM_Start(int a4);
int adxf_init_cache_p2(int a4, int a5, int a6, int a7);
int mwRnaGetAutoSw(int a4);
int kamui_write_region_end_entry(int a4);
void kmiSetFogDMA(int a4, int a5, int a6, int a7);
void modem_cmd_load_ois(void);
void modem_drop_the_link(void);
void modem_flush_v42bis_coder(void);
void render_color_scale_set_both(float f4, float f5, float f6);
void sprite_material_free_handle(int a4);















int render_palette_store_entries(int a4, int a5, int a6)
{
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;
    int t7;
    int t8;

    if ((*(signed char *)(((int)_builtin_get_gbr() + 1))) != 3) {
        t1 = (a4 << 2);
        t2 = a5;
        t3 = a6;
        for (;;) {
            t4 = *(short *)((t2 + 0x0));
            t2 = (t2 + 0x2);
            t3 = (t3 - 0x1);
            *(unsigned short *)((t1 + 0xC8B8640)) = t4;
            t1 = (t1 + 0x4);
            if (t3 == 0) {
                break;
            }
        }
        *(unsigned char *)(((int)_builtin_get_gbr() + 0)) = 0x1;
        return 0x1;
    }
    t5 = (a4 << 2);
    t6 = a5;
    t7 = a6;
    for (;;) {
        t8 = *(int *)((t6 + 0x0));
        t6 = (t6 + 0x4);
        t7 = (t7 - 0x1);
        *(unsigned int *)((t5 + 0xC8B8640)) = t8;
        t5 = (t5 + 0x4);
        if (t7 == 0) {
            break;
        }
    }
    *(unsigned char *)(((int)_builtin_get_gbr() + 0)) = 0x1;
    return 0x1;
}

































int pd_vms_lcd_blt_flip_h(int a4, int a5)
{
    int t0;
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;
    int t7;

    t0 = 0x20;
    t1 = (a4 + 0x5);
    t2 = a5;
    for (;;) {
        t3 = 0x6;
        for (;;) {
            t4 = 0x1;
            t5 = 0x0;
            t6 = 0x8;
            for (;;) {
                t7 = *(signed char *)((t2 + 0x0));
                t2 = (t2 + 0x1);
                if ((t7 & 8) != 0) {
                    t5 = (t5 | t4);
                }
                t4 = (t4 << 1);
                t6 = (t6 - 0x1);
                if (t6 == 0) {
                    break;
                }
            }
            *(unsigned char *)((t1 + 0x0)) = t5;
            t1 = (t1 - 1);
            t3 = (t3 - 0x1);
            if (t3 == 0) {
                break;
            }
        }
        t0 = (t0 - 0x1);
        t1 = (t1 + 0xC);
        if (t0 == 0) {
            break;
        }
    }
    return t7;
}











void modem_scc_set_md_ier(int a4, int a5);
































































































































































































int adxf_init_cache_p2(int a4, int a5, int a6, int a7)
{
    int t1;

    adxf_purge_all();
    *(unsigned int *)0xFF00001C = ((a4 & 0xFFFFF7FF) | 0x800);
    t1 = *(int *)0xFF00001C;
    *(unsigned int *)0xFF00001C = ((t1 & 0xFFFFFFF7) | 0x8);
    return ((t1 & 0xFFFFFFF7) | 0x8);
}
















