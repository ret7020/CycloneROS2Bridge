#include "dds/dds.h"
#include "msgs/std_msg_string.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    dds_entity_t participant;
    dds_entity_t topic;
    dds_entity_t writer;
    dds_entity_t publisher;
    dds_return_t rc;
    std_msgs_msg_dds__String_ msg;

    participant = dds_create_participant(DDS_DOMAIN_DEFAULT, NULL, NULL);
    if (participant < 0) {
        printf("dds_create_participant failed: %s\n", dds_strretcode(-participant));
        return -1;
    }

    publisher = dds_create_publisher(participant, NULL, NULL);
    topic = dds_create_topic(
        participant, &std_msgs_msg_dds__String__desc,
        "rt/chatter",
        NULL, NULL);

    writer = dds_create_writer(publisher, topic, NULL, NULL);
    for (long i = 0; i < 100000; i++) {
        char buf[64];
        snprintf(buf, sizeof(buf), "Hello from CycloneDDS (%ld)", i);
        msg.data = buf;

        rc = dds_write(writer, &msg);
        if (rc != DDS_RETCODE_OK)
            printf("dds_write failed: %s\n", dds_strretcode(-rc));

        printf("Published: %s\n", buf);
        sleep(1);
    }

    dds_delete(participant);
    return 0;
}

