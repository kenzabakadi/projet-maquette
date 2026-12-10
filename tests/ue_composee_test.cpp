#include "doctest.h"
#include "ue_composee.h"

TEST_CASE("[ue_composee] Une UE composée est vide à sa création")
{
    ue_composee communication{"INF5C", "Communication", 3, 2};

    CHECK_EQ(communication.code(), "INF5C");
    CHECK_EQ(communication.ects(), 3);
    CHECK_EQ(communication.nombre_elements(), 0);
}
