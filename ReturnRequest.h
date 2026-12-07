// ReturnRequest.h - one customer's request to pick up a returned product
#ifndef RETURNREQUEST_H
#define RETURNREQUEST_H

#include "Common.h"

class ReturnRequest {
    int  id;
    char customer[40];
    char product[40];
    int  area;        // index in the Scheduler's area list
    bool scheduled;
    int  slotId;      // slot number once scheduled, else 0
public:
    ReturnRequest() : id(0), area(-1), scheduled(false), slotId(0) {
        customer[0] = '\0';
        product[0]  = '\0';
    }

    // The Scheduler checks the area before calling this
    void set(int id_, const char* cust, const char* prod, int area_) {
        if (cust[0] == '\0' || prod[0] == '\0')
            throw SchedulerException("Customer name and product name cannot be empty.");
        id = id_;
        std::strncpy(customer, cust, 39);  customer[39] = '\0';
        std::strncpy(product,  prod, 39);  product[39]  = '\0';
        area = area_;
        scheduled = false;
        slotId = 0;
    }

    void assignTo(int slot) { scheduled = true; slotId = slot; }

    int         getId()       const { return id; }
    const char* getCustomer() const { return customer; }
    const char* getProduct()  const { return product; }
    int         getArea()     const { return area; }
    bool        isScheduled() const { return scheduled; }
    int         getSlotId()   const { return slotId; }
};

#endif
