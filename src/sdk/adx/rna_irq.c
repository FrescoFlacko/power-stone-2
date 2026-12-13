/* @unit 0c2dc160-0c2dc190 */
/* Save the current interrupt mask and enter the middleware critical section. */
void mw_rna_lock_critical_section(unsigned int *mask)
{
    *mask = _builtin_get_imask();
    _builtin_set_imask(15);
}

/* Restore the saved mask. set_imask selects its low four bits. */
void mw_rna_unlock_critical_section(int *mask)
{
    _builtin_set_imask(*mask);
}
