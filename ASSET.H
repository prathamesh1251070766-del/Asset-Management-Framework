#ifndef ASSET_H
#define ASSET_H

#include <iostream.h>
#include <fstream.h>
#include <iomanip.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define TEXT_SIZE 64
#define MAX_ASSETS 300

class asset{
    protected:
        char id[TEXT_SIZE], name[TEXT_SIZE], department[TEXT_SIZE], location[TEXT_SIZE];
        char status[TEXT_SIZE], description[TEXT_SIZE], expiry[TEXT_SIZE], holder[TEXT_SIZE];
        char expected_return[TEXT_SIZE], serial[TEXT_SIZE], vendor[TEXT_SIZE], date[TEXT_SIZE];
        char next_maintenance[TEXT_SIZE], condition[TEXT_SIZE], category[TEXT_SIZE];
        double cost;
        int quantity, active_count, maintenance_count, assignment_count, criticality;
    public:
        asset();
        virtual ~asset();
        virtual int is_physical() = 0;
        virtual void show() = 0;
        void show_details();
        void set_data(const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,const char *,double,int,int,int,int,int);
        void serialize(ostream &);
        int deserialize(char *);
        const char *get_id();
        const char *get_name();
        const char *get_category();
        const char *get_serial();
        const char *get_department();
        const char *get_status();
        const char *get_holder();
        const char *get_expiry();
        const char *get_expected_return();
        const char *get_next_maintenance();
        int get_physical();
        int get_active();
        int get_quantity();
        int get_maintenance_count();
        void set_status(const char *);
        void set_holder(const char *);
        void set_return(const char *);
        void set_expiry(const char *);
        void set_maintenance(const char *,const char *);
        void set_active(int);
        void set_department(const char *);
        void add_assignment();
        void copy_from(const asset *);
};

class physical_asset: public asset{
    public:
        virtual int is_physical();
        virtual void show();
};

class laptop: public physical_asset{
    public:
        laptop();
};

class printer: public physical_asset{
    public:
        printer();
};

class projector: public physical_asset{
    public:
        projector();
};

class vehicle: public physical_asset{
    public:
        vehicle();
};

class digital_asset: public asset{
    public:
        virtual int is_physical();
        virtual void show();
};

class software_licence: public digital_asset{
    public:
        software_licence();
};

class cloud_subscription: public digital_asset{
    public:
        cloud_subscription();
};

class domain_registration: public digital_asset{
    public:
        domain_registration();
};

#endif
