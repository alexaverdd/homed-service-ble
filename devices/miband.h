#ifndef DEVICES_MIBAND_H
#define DEVICES_MIBAND_H

#include "device.h"

class MiBand : public DeviceObject
{

public:

    MiBand(const QString &address, const QString &name, QMap <QString, QVariant> &exposeOptions) :
        DeviceObject(address, name, exposeOptions)
    {
        m_type = "miband";
        m_exposeOptions.insert("steps", QMap <QString, QVariant> {
            {"type", "sensor"},
            {"state", "total_increasing"},
            {"unit", "steps"},
            {"icon", "mdi:walk"}
        });
    }

    bool parseData(const QString &uuid, const QByteArray &data) override;
    quint16 availabilityTimeout(void) override { return 15; }

};

#endif
