#ifndef ASSETMG_H
#define ASSETMG_H

#include "ASSET.H"

class asset_manager{
    asset *items[MAX_ASSETS];
    int count;
    int integrity_error;
    int save_on_destroy;
    int legacy_data_file;
    char data_file[TEXT_SIZE];
    asset *make_asset(const char *);
        asset *snapshot(asset *);
        int validate_file(const char *);
        int audit(const char *,const char *,const char *,const char *);
        int commit_change(asset *,asset *,const char *,const char *,const char *);
    public:
        asset_manager();
        ~asset_manager();
        int load();
        int save();
        int data_locked();
        const char *data_filename();
        int register_asset(asset *);
        asset *find(const char *);
        int serial_in_use(const char *);
        void list();
        void search_name(const char *);
        int details(const char *);
        void filter(int,const char *);
        int assign(const char *,const char *,const char *,const char *);
        int return_asset(const char *,const char *);
        int maintain(const char *,const char *,const char *,const char *);
        int complete_maintenance(const char *);
        int digital_change(const char *,int);
        int retire(const char *);
        void alerts(const char *);
        void report();
        void audit_history();
        int size();
        void disable_autosave();
};
#endif
