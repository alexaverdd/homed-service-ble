#include "miband.h"

bool MiBand::parseData(const QString &uuid, const QByteArray &data)
{
    const Endpoint &endpoint = m_endpoints.value(DEFAULT_ENDPOINT);
    quint32 steps;

    if (uuid != SERVICE_UUID_MIBAND || data.size() != 4)
        return false;

    steps = static_cast <quint32> (static_cast <quint8> (data.at(0))) |
            static_cast <quint32> (static_cast <quint8> (data.at(1))) << 8 |
            static_cast <quint32> (static_cast <quint8> (data.at(2))) << 16 |
            static_cast <quint32> (static_cast <quint8> (data.at(3))) << 24;

    if (addExpose("steps"))
        emit deviceUpdated(this);

    if (endpoint->properties().contains("steps") && endpoint->properties().value("steps").toUInt() == steps)
        return false;

    endpoint->properties().insert("steps", steps);
    emit endpointUpdated(this);

    return true;
}
