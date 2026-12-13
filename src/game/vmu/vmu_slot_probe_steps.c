/* @unit 0c04666c-0c0472e8 @fill 00 -extra=a=400 */

typedef struct {
    char pad0[4];
    unsigned char mode[6];
    char pad10[8];
    short timer[2];
    char pad22[16];
    unsigned char f26;
} Scene;

extern Scene scene_state;
extern unsigned char vmu_slot_state[4];
extern int vmu_net_slot_mask(void);
extern int vmu_backup_device_switch_step(int);
extern void vmu_player_prefs_load_defaults(int);
void vmu_slot_refresh_readiness(void);
void vmu_slot_apply_presence_mask(void);

void vmu_slot_probe_eight_devices_step(void)
{
    int r;

    switch (scene_state.mode[4]) {
    case 0:
        if (vmu_slot_state[0] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 1) {
                scene_state.mode[4]++;
            } else {
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 1:
        if ((r = vmu_backup_device_switch_step(0)) != -1) {
            if (r == 0) {
                vmu_slot_state[0] = 3;
                vmu_player_prefs_load_defaults(0);
            } else {
                vmu_slot_state[0] = 4;
            }
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
        }
        break;
    case 2:
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 2) {
                scene_state.mode[4]++;
            } else {
                vmu_slot_state[0] = 4;
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 3:
        if ((r = vmu_backup_device_switch_step(1)) != -1) {
            if (r == 0) {
                vmu_slot_state[0] = 3;
                vmu_player_prefs_load_defaults(0);
            } else {
                vmu_slot_state[0] = 4;
            }
            scene_state.mode[4]++;
        }
        break;
    case 4:
        if (vmu_slot_state[1] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 4) {
                scene_state.mode[4]++;
            } else {
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 5:
        if ((r = vmu_backup_device_switch_step(2)) != -1) {
            if (r == 0) {
                vmu_slot_state[1] = 3;
                vmu_player_prefs_load_defaults(1);
            } else {
                vmu_slot_state[1] = 4;
            }
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
        }
        break;
    case 6:
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 8) {
                scene_state.mode[4]++;
            } else {
                vmu_slot_state[1] = 4;
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 7:
        if ((r = vmu_backup_device_switch_step(3)) != -1) {
            if (r == 0) {
                vmu_slot_state[1] = 3;
                vmu_player_prefs_load_defaults(1);
            } else {
                vmu_slot_state[1] = 4;
            }
            scene_state.mode[4]++;
        }
        break;
    case 8:
        if (vmu_slot_state[2] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 16) {
                scene_state.mode[4]++;
            } else {
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 9:
        if ((r = vmu_backup_device_switch_step(4)) != -1) {
            if (r == 0) {
                vmu_slot_state[2] = 3;
                vmu_player_prefs_load_defaults(2);
            } else {
                vmu_slot_state[2] = 4;
            }
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
        }
        break;
    case 10:
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 32) {
                scene_state.mode[4]++;
            } else {
                vmu_slot_state[2] = 4;
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 11:
        if ((r = vmu_backup_device_switch_step(5)) != -1) {
            if (r == 0) {
                vmu_slot_state[2] = 3;
                vmu_player_prefs_load_defaults(2);
            } else {
                vmu_slot_state[2] = 4;
            }
            scene_state.mode[4]++;
        }
        break;
    case 12:
        if (vmu_slot_state[3] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 64) {
                scene_state.mode[4]++;
            } else {
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 13:
        if ((r = vmu_backup_device_switch_step(6)) != -1) {
            if (r == 0) {
                vmu_slot_state[3] = 3;
                vmu_player_prefs_load_defaults(3);
            } else {
                vmu_slot_state[3] = 4;
            }
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
        }
        break;
    case 14:
        if ((r = vmu_net_slot_mask()) != -1) {
            if (r & 128) {
                scene_state.mode[4]++;
            } else {
                vmu_slot_state[3] = 4;
                scene_state.mode[4]++;
                scene_state.mode[4]++;
                break;
            }
        } else
            break;
    case 15:
        if ((r = vmu_backup_device_switch_step(7)) != -1) {
            if (r == 0) {
                vmu_slot_state[3] = 3;
                vmu_player_prefs_load_defaults(3);
            } else {
                vmu_slot_state[3] = 4;
            }
            scene_state.mode[4]++;
        }
        break;
    default:
        if (scene_state.timer[1] <= 120) {
            scene_state.mode[3]++;
            scene_state.mode[4] = 0;
        } else {
            vmu_slot_refresh_readiness();
            vmu_slot_apply_presence_mask();
            scene_state.mode[4] = 0;
        }
        break;
    }
}

void vmu_slot_probe_paired_ports_step(void)
{
    int r;

    switch (scene_state.mode[4]) {
    case 0:
        if (vmu_slot_state[0] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 4) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[0] = 4;
            vmu_slot_state[1] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 1:
        if ((r = vmu_backup_device_switch_step(2)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[0] = 3;
            vmu_slot_state[1] = 3;
            vmu_player_prefs_load_defaults(0);
            vmu_player_prefs_load_defaults(1);
        } else {
            vmu_slot_state[0] = 4;
            vmu_slot_state[1] = 4;
        }
        scene_state.mode[4]++;
        return;
    case 2:
        if (vmu_slot_state[2] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 16) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[2] = 4;
            vmu_slot_state[3] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 3:
        if ((r = vmu_backup_device_switch_step(4)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[2] = 3;
            vmu_slot_state[3] = 3;
            vmu_player_prefs_load_defaults(2);
            vmu_player_prefs_load_defaults(3);
        } else {
            vmu_slot_state[2] = 4;
            vmu_slot_state[3] = 4;
        }
        scene_state.mode[4]++;
        return;
    default:
        if (scene_state.timer[1] <= 120) {
            scene_state.mode[3]++;
        } else {
            vmu_slot_refresh_readiness();
            vmu_slot_apply_presence_mask();
        }
        scene_state.mode[4] = 0;
        break;
    }
}

void vmu_slot_probe_two_ports_step(void)
{
    int r;

    switch (scene_state.mode[4]) {
    case 0:
        if (vmu_slot_state[0] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 4) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[0] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 1:
        if ((r = vmu_backup_device_switch_step(2)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[0] = 3;
            vmu_player_prefs_load_defaults(0);
        } else {
            vmu_slot_state[0] = 4;
        }
        scene_state.mode[4]++;
        return;
    case 2:
        if (vmu_slot_state[1] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 16) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[1] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 3:
        if ((r = vmu_backup_device_switch_step(4)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[1] = 3;
            vmu_player_prefs_load_defaults(1);
        } else {
            vmu_slot_state[1] = 4;
        }
        scene_state.mode[4]++;
        return;
    default:
        if (scene_state.timer[1] <= 120) {
            scene_state.mode[3]++;
        } else {
            vmu_slot_refresh_readiness();
            vmu_slot_apply_presence_mask();
        }
        scene_state.mode[4] = 0;
        break;
    }
}

void vmu_slot_probe_four_ports_step(void)
{
    int r;

    switch (scene_state.mode[4]) {
    case 0:
        if (vmu_slot_state[0] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 4) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[0] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 1:
        if ((r = vmu_backup_device_switch_step(2)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[0] = 3;
            vmu_player_prefs_load_defaults(0);
        } else {
            vmu_slot_state[0] = 4;
        }
        scene_state.mode[4]++;
        return;
    case 2:
        if (vmu_slot_state[1] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 8) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[1] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 3:
        if ((r = vmu_backup_device_switch_step(3)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[1] = 3;
            vmu_player_prefs_load_defaults(1);
        } else {
            vmu_slot_state[1] = 4;
        }
        scene_state.mode[4]++;
        return;
    case 4:
        if (vmu_slot_state[2] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 16) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[2] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 5:
        if ((r = vmu_backup_device_switch_step(4)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[2] = 3;
            vmu_player_prefs_load_defaults(2);
        } else {
            vmu_slot_state[2] = 4;
        }
        scene_state.mode[4]++;
        return;
    case 6:
        if (vmu_slot_state[3] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            return;
        if (r & 32) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[3] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            break;
        }
    case 7:
        if ((r = vmu_backup_device_switch_step(5)) == -1)
            return;
        if (r == 0) {
            vmu_slot_state[3] = 3;
            vmu_player_prefs_load_defaults(3);
        } else {
            vmu_slot_state[3] = 4;
        }
        scene_state.mode[4]++;
        return;
    default:
        if (scene_state.timer[1] <= 120) {
            scene_state.mode[3]++;
        } else {
            vmu_slot_refresh_readiness();
            vmu_slot_apply_presence_mask();
        }
        scene_state.mode[4] = 0;
        break;
    }
}

void vmu_slot_probe_dual_device_step(void)
{
    int r;

    switch (scene_state.mode[4]) {
    case 0:
        if (vmu_slot_state[0] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            return;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            break;
        if (r & 4) {
            scene_state.mode[4]++;
        } else {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            return;
        }
    case 1:
        if ((r = vmu_backup_device_switch_step(2)) == -1)
            break;
        if (r == 0) {
            vmu_slot_state[0] = 3;
            vmu_player_prefs_load_defaults(0);
        } else {
            vmu_slot_state[0] = 4;
        }
        scene_state.mode[4]++;
        scene_state.mode[4]++;
        scene_state.mode[4]++;
        return;
    case 2:
        if ((r = vmu_net_slot_mask()) == -1)
            break;
        if (r & 8) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[0] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            return;
        }
    case 3:
        if ((r = vmu_backup_device_switch_step(3)) == -1)
            break;
        if (r == 0) {
            vmu_slot_state[0] = 3;
            vmu_player_prefs_load_defaults(0);
        } else {
            vmu_slot_state[0] = 4;
        }
        scene_state.mode[4]++;
        return;
    case 4:
        if (vmu_slot_state[1] != 2) {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            return;
        }
        if ((r = vmu_net_slot_mask()) == -1)
            break;
        if (r & 16) {
            scene_state.mode[4]++;
        } else {
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            return;
        }
    case 5:
        if ((r = vmu_backup_device_switch_step(4)) == -1)
            break;
        if (r == 0) {
            vmu_slot_state[1] = 3;
            vmu_player_prefs_load_defaults(1);
        } else {
            vmu_slot_state[1] = 4;
        }
        scene_state.mode[4]++;
        scene_state.mode[4]++;
        scene_state.mode[4]++;
        return;
    case 6:
        if ((r = vmu_net_slot_mask()) == -1)
            break;
        if (r & 32) {
            scene_state.mode[4]++;
        } else {
            vmu_slot_state[1] = 4;
            scene_state.mode[4]++;
            scene_state.mode[4]++;
            return;
        }
    case 7:
        if ((r = vmu_backup_device_switch_step(5)) == -1)
            break;
        if (r == 0) {
            vmu_slot_state[1] = 3;
            vmu_player_prefs_load_defaults(1);
        } else {
            vmu_slot_state[1] = 4;
        }
        scene_state.mode[4]++;
        return;
    default:
        if (scene_state.timer[1] <= 120) {
            scene_state.mode[3]++;
        } else {
            vmu_slot_refresh_readiness();
            vmu_slot_apply_presence_mask();
        }
        scene_state.mode[4] = 0;
        break;
    }
}

extern unsigned char active_player_mask;

void vmu_slot_refresh_readiness(void)
{
    signed char low, ready;
    register unsigned char(*slots)[4];
    if (vmu_net_slot_mask() == -1)
        return;

    slots = &vmu_slot_state;
    low = 0;
    ready = 1;
    if ((*slots)[0] < 2) {
        if ((vmu_net_slot_mask() & ready) || (vmu_net_slot_mask() & 2))
            (*slots)[0] = ready;
        else
            (*slots)[0] = low;
    }
    if ((*slots)[1] < 2) {
        if ((vmu_net_slot_mask() & 4) || (vmu_net_slot_mask() & 8))
            (*slots)[1] = ready;
        else
            (*slots)[1] = low;
    }
    if ((*slots)[2] < 2) {
        if ((vmu_net_slot_mask() & 16) || (vmu_net_slot_mask() & 32))
            (*slots)[2] = ready;
        else
            (*slots)[2] = low;
    }
    if ((*slots)[3] < 2) {
        if ((vmu_net_slot_mask() & 64) || (vmu_net_slot_mask() & 128))
            (*slots)[3] = ready;
        else
            (*slots)[3] = low;
    }
}

void vmu_slot_apply_presence_mask(void)
{
    if (active_player_mask & 1) {
        if (vmu_slot_state[0] == 1)
            vmu_slot_state[0] = 2;
    } else {
        vmu_slot_state[0] = 0;
    }
    if (active_player_mask & 2) {
        if (vmu_slot_state[1] == 1)
            vmu_slot_state[1] = 2;
    } else {
        vmu_slot_state[1] = 0;
    }
    if (active_player_mask & 4) {
        if (vmu_slot_state[2] == 1)
            vmu_slot_state[2] = 2;
    } else {
        vmu_slot_state[2] = 0;
    }
    if (active_player_mask & 8) {
        if (vmu_slot_state[3] == 1)
            vmu_slot_state[3] = 2;
    } else {
        vmu_slot_state[3] = 0;
    }
}

void vmu_slot_advance_result_states(void)
{
    if (vmu_slot_state[0] == 3)
        vmu_slot_state[0] = 5;
    if (vmu_slot_state[0] == 4)
        vmu_slot_state[0] = 6;
    if (vmu_slot_state[1] == 3)
        vmu_slot_state[1] = 5;
    if (vmu_slot_state[1] == 4)
        vmu_slot_state[1] = 6;
    if (vmu_slot_state[2] == 3)
        vmu_slot_state[2] = 5;
    if (vmu_slot_state[2] == 4)
        vmu_slot_state[2] = 6;
    if (vmu_slot_state[3] == 3)
        vmu_slot_state[3] = 5;
    if (vmu_slot_state[3] == 4)
        vmu_slot_state[3] = 6;
}

typedef struct {
    signed char visible;
    char pad1[5];
    short timer;
    char pad8[100];
    float x, y;
} VmuPromptIcon;

typedef struct {
    char pad0[20];
    signed char phase;
    char pad21[7];
    short timer, substate;
    char pad32[136];
    signed char visible;
    char pad169[27];
    VmuPromptIcon *icon;
} VmuPrompt;

extern int common_model_bank;
extern int model_bank_bind_single_part(char *, int, int, unsigned int);
extern void object_destroy_and_unlink(char *);

void vmu_slot_tick_prompt_icon(VmuPrompt *p)
{
    VmuPromptIcon *q;
    int resource;
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->timer = 30;
        p->substate = 0;
        ++p->phase;
        /* fall through */
    case 1:
        if (--p->timer)
            return;
        p->timer = 30;
        switch (p->substate) {
        case 0:
            p->substate = 1;
            q = p->icon;
            q->visible = 0;
            return;
        case 1:
            p->substate = 0;
            switch (scene_state.f26) {
            case 0:
                resource = 116;
                break;
            case 1:
                resource = 116;
                break;
            default:
                resource = 120;
                break;
            }
            q = p->icon;
            model_bank_bind_single_part((char *)q, 0, resource, common_model_bank);
            q->visible = 1;
            q->timer = 31;
            q->x = -234.0f;
            q->y = 192.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)p);
        break;
    }
}
