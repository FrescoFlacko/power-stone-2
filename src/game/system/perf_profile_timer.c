/* @unit 0c056e80-0c056fc8 @fill 00 */
#include "ps2_system.h"
/* perf_profile_reset's view: the vertex depths (PerfMeterVertex.z) as rows at +0x78. */
typedef struct {
    float value;
    char pad[28];
} Row;
typedef struct {
    char pad[120];
    Row r0;
    Row r1;
    Row r2;
    Row r3;
} Model;
typedef PerfSample Sample;

extern PerfMeterModel perf_meter_model;
#define perf_meter_model (*(Model *)&perf_meter_model) /* this unit's view */
extern int perf_profile_material;
extern Sample perf_profile_samples[];
extern int perf_profile_sample_count;
extern int perf_profile_frame_time[];
extern int perf_profile_render_load[];
extern int perf_render_list_counts[];
#define perf_render_list_counts (*(int *)&perf_render_list_counts) /* this unit's view */
extern int perf_profile_frame_counter;

extern int material_load_all_direct(Model *, void *);
extern int tmu0_stopwatch_elapsed(void);
extern int timer_read_kamui_load(void);
extern void timer_refresh_kamui_metrics(void);
extern void tmu0_stopwatch_start(void);
extern void render_snapshot_list_counters(void);
extern void tmu0_stopwatch_sample_discard(void);
extern void render_diff_list_counters(int *);

void perf_profile_reset(void)
{
    Model *m = &perf_meter_model;
    material_load_all_direct(m, &perf_profile_material);
    m->r0.value = m->r1.value = m->r2.value = m->r3.value = -1.0f;
    perf_profile_sample_count = 0;
}

void perf_profile_begin_sample(int arg)
{
    if (perf_profile_sample_count < 32) {
        perf_profile_samples[perf_profile_sample_count].first = tmu0_stopwatch_elapsed();
        perf_profile_samples[perf_profile_sample_count].last = arg;
    }
}

void perf_profile_end_sample(void)
{
    perf_profile_samples[perf_profile_sample_count].mid = tmu0_stopwatch_elapsed();
    if (perf_profile_sample_count < 32)
        perf_profile_sample_count++;
}

void perf_profile_frame_begin(void)
{
    perf_profile_render_load[0] = timer_read_kamui_load();
    timer_refresh_kamui_metrics();
    tmu0_stopwatch_start();
    render_snapshot_list_counters();
}

void perf_profile_frame_end(void)
{
    perf_profile_frame_time[0] = tmu0_stopwatch_elapsed();
    tmu0_stopwatch_sample_discard();
    if (perf_profile_frame_counter)
        render_diff_list_counters(&perf_render_list_counts);
    else
        perf_profile_frame_counter++;
}

int perf_profile_get_frame_start(void)
{
    return perf_profile_render_load[0];
}

int perf_profile_get_frame_end(void)
{
    return perf_profile_frame_time[0];
}
