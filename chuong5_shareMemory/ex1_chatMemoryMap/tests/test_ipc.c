#include <assert.h>
#include <string.h>
#include <stdio.h>

#include "../src/ipc_utils.h"

int main(void) {
    ChatMessage msg;
    const char *long_sender = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    const char *long_text =
        "This is a very long text message that exceeds the fixed buffer size. "
        "It should be truncated by pack_message to avoid any buffer overflow or memory corruption.";

    pack_message(long_sender, long_text, &msg);
    assert(msg.is_new == 1);
    assert(msg.sender[CHAT_SENDER_LEN - 1] == '\0');
    assert(msg.message[CHAT_MESSAGE_LEN - 1] == '\0');
    assert(strncmp(msg.sender, "ABCDEFGHIJKLMNOPQRSTUVWXYZ012345", CHAT_SENDER_LEN - 1) == 0);
    assert(strlen(msg.message) < CHAT_MESSAGE_LEN);

    char formatted[128];
    int ok = format_history_entry(&msg, formatted, sizeof(formatted));
    assert(ok == 0);
    assert(strstr(formatted, "Client") == NULL || strstr(formatted, "Server") == NULL);

    char small_buf[8];
    int overflow_ok = format_history_entry(&msg, small_buf, sizeof(small_buf));
    assert(overflow_ok == -1);

    printf("All IPC utility tests passed.\n");
    return 0;
}
