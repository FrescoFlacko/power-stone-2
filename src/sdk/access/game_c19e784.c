/* @unit 0c19e784-0c19e78e */
typedef struct { int first, second; } Slot;
typedef struct { char pad[48]; Slot *slot; } Dispatch;
int ppp_pap_store_credentials(int first, int second, Dispatch *dispatch)
{
    Slot *slot = dispatch->slot;
    slot->first = first;
    slot->second = second;
    return 0;
}
