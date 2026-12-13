/* @unit 0c11e1e0-0c11e20c */
int actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_set_matched_animation_pair(int a4, int a5, int a6, int a7)
{
    return (actor_set_animation_pair(a4, a5, a6, a7, a5, a6, a7));
}
