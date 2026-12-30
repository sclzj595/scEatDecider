#ifndef IREPOSITORY_H
#define IREPOSITORY_H

#include <QString>

template<typename T>
class IRepository
{
public:
    virtual ~IRepository() = default;

    virtual bool save(const T& entity) = 0;
    virtual bool remove(const QString& id) = 0;
    virtual T findById(const QString& id) = 0;
    virtual QList<T> findAll() = 0;
};

#endif // IREPOSITORY_H