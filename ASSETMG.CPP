#include "ASSETMG.H"
#include <stdlib.h>
#include <ctype.h>

static void safe_copy(char *d,const char *s){
    if(!s){
        s="";
    }
    strncpy(d,s,TEXT_SIZE-1);
    d[TEXT_SIZE-1]=0;
}

static int copy_file_contents(const char *source,const char *target){
    ifstream in(source);
    ofstream out(target);
    char line[1200];
    if(!in||!out){
        return 0;
    }
    while(in.getline(line,1200)){
        out<<line<<endl;
        if(!out.good()){
            in.close();
            out.close();
            return 0;
        }
    }
    if(in.fail()&&!in.eof()){
        in.close();
        out.close();
        return 0;
    }
    in.close();
    out.close();
    return out.good();
}

static int same_file_contents(const char *left,const char *right){
    ifstream a(left),b(right);
    int ca,cb;
    if(!a||!b){
        return 0;
    }
    while(1){
        ca=a.get();
        cb=b.get();
        if(ca!=cb){
            return 0;
        }
        if(ca==EOF){
            return 1;
        }
    }
}

static int restore_previous_file(const char *previous,const char *target){
    remove(target);
    if(rename(previous,target)==0){
        return 1;
    }
    if(copy_file_contents(previous,target)&&same_file_contents(previous,target)){
        remove(previous);
        return 1;
    }
    cout<<"WARNING: the previous file could not be restored. Its recovery copy remains at "<<previous<<"; preserve that file."<<endl;
    return 0;
}

static int install_file(const char *staged,const char *target,const char *previous){
    ifstream previous_probe(previous);
    if(previous_probe){
        previous_probe.close();
        return 0;
    }
    previous_probe.close();
    ifstream target_probe(target);
    int had_target=target_probe.good();
    target_probe.close();
    if(had_target&&rename(target,previous)!=0){
        return 0;
    }
    if(rename(staged,target)!=0){
        if(had_target&&!restore_previous_file(previous,target)){
            return 0;
        }
        return 0;
    }
    return 1;
}

static int valid_integer_field(const char *text){
    char *end;
    long value;
    if(text[0]==0){
        return 0;
    }
    value=strtol(text,&end,10);
    return *end==0&&value>=0&&value<=32767;
}

static int valid_cost_field(const char *text){
    char *end;
    double value;
    if(text[0]==0){
        return 0;
    }
    value=strtod(text,&end);
    return *end==0&&value>=0.0&&value<=999999999.0;
}

static int valid_date_field(const char *text){
    int i,year,month,day,days;
    if(text[0]==0){
        return 1;
    }
    if(strlen(text)!=10||text[4]!='-'||text[7]!='-'){
        return 0;
    }
    for(i=0; i<10; i++){
        if(i!=4&&i!=7&&!isdigit(text[i])){
            return 0;
        }
    }
    year=atoi(text);
    month=atoi(text+5);
    day=atoi(text+8);
    if(year<1900||month<1||month>12){
        return 0;
    }
    days=31;
    if(month==4||month==6||month==9||month==11){
        days=30;
    }
    if(month==2){
        days=28;
        if(year%400==0||(year%4==0&&year%100!=0)){
            days=29;
        }
    }
    return day>=1&&day<=days;
}

asset_manager::asset_manager(){
    int i;
    count=0;
    integrity_error=0;
    save_on_destroy=1;
    legacy_data_file=0;
    safe_copy(data_file,"assets.txt");
    for(i=0; i<MAX_ASSETS; i++){
        items[i]=0;
    }
    load();
}

asset_manager::~asset_manager(){
    int i;
    if(save_on_destroy&&!integrity_error){
        save();
    }
    for(i=0; i<count; i++){
        delete items[i];
    }
}

asset *asset_manager::make_asset(const char *type){
    if(strcmp(type,"Laptop")==0){
        return new laptop;
    }
    if(strcmp(type,"Printer")==0){
        return new printer;
    }
    if(strcmp(type,"Projector")==0){
        return new projector;
    }
    if(strcmp(type,"Vehicle")==0){
        return new vehicle;
    }
    if(strcmp(type,"Software")==0){
        return new software_licence;
    }
    if(strcmp(type,"Cloud")==0){
        return new cloud_subscription;
    }
    if(strcmp(type,"Domain")==0){
        return new domain_registration;
    }
    return 0;
}

int asset_manager::load(){
    ifstream probe(data_file);
    ifstream in;
    static char line[1200],temp[1200];
    char *p,*category;
    int loaded=0,i;
    integrity_error=0;
    if(!probe){
        probe.close();
        if(!legacy_data_file&&strcmp(data_file,"assets.txt")==0){
            ifstream old_data("assets.dat");
            if(!old_data){
                return 0;
            }
            old_data.close();
            safe_copy(data_file,"assets.dat");
            legacy_data_file=1;
        }
        else{
            return 0;
        }
    }
    probe.close();
    in.open(data_file);
    if(!in){
        integrity_error=1;
        return 0;
    }
    if(!validate_file(data_file)){
        integrity_error=1;
        return 0;
    }
    while(in.getline(line,1200)&&count<MAX_ASSETS){
        strncpy(temp,line,1199);
        temp[1199]=0;
        category=temp;
        for(i=0; i<2; i++){
            p=strchr(category,'|');
            if(!p){
                break;
            }
            *p=0;
            category=p+1;
        }
        if(i!=2){
            integrity_error=1;
            continue;
        }
        p=strchr(category,'|');
        if(p){
            *p=0;
        }
        items[count]=make_asset(category);
        if(items[count]&&items[count]->deserialize(line)){
            count++;
            loaded++;
        }
        else{
            integrity_error=1;
            if(items[count]){
                delete items[count];
            }
            items[count]=0;
        }
    }
    if(in.fail()&&!in.eof()){
        integrity_error=1;
    }
    in.close();
    return loaded;
}

asset *asset_manager::snapshot(asset *source){
    if(source==0){
        return 0;
    }
    asset *copy=make_asset(source->get_category());
    if(copy){
        copy->copy_from(source);
    }
    return copy;
}

int asset_manager::validate_file(const char *filename){
    ifstream in(filename);
    static asset *checked[MAX_ASSETS];
    static char line[1200],fields[1200];
    char *values[21],*p;
    int used=0,i,j,valid=1;
    for(i=0; i<MAX_ASSETS; i++){
        checked[i]=0;
    }
    if(!in){
        return 0;
    }
    while(in.getline(line,1200)){
        if(used>=MAX_ASSETS){
            valid=0;
            break;
        }
        strncpy(fields,line,1199);
        fields[1199]=0;
        values[0]=fields;
        for(i=0; i<20; i++){
            p=strchr(values[i],'|');
            if(!p){
                break;
            }
            *p=0;
            values[i+1]=p+1;
        }
        if(i!=20||strchr(values[20],'|')){
            valid=0;
            break;
        }
        checked[used]=make_asset(values[2]);
        if(!checked[used]||!checked[used]->deserialize(line)||!strlen(checked[used]->get_id())||!strlen(checked[used]->get_name())||!valid_cost_field(values[15])||!valid_integer_field(values[16])||!valid_integer_field(values[17])||!valid_integer_field(values[18])||!valid_integer_field(values[19])||!valid_integer_field(values[20])||!valid_date_field(values[7])||!valid_date_field(values[9])||!valid_date_field(values[12])||!valid_date_field(values[13])){
            valid=0;
            break;
        }
        if(checked[used]->get_quantity()<1||(strcmp(checked[used]->get_category(),"Software")==0&&checked[used]->get_active()>checked[used]->get_quantity())){
            valid=0;
            break;
        }
        for(j=0; j<used; j++){
            if(strcmp(checked[j]->get_id(),checked[used]->get_id())==0){
                valid=0;
            }
            if(checked[j]->get_physical()&&checked[used]->get_physical()&&strlen(checked[used]->get_serial())&&strcmp(checked[j]->get_serial(),checked[used]->get_serial())==0){
                valid=0;
            }
        }
        if(!valid){
            break;
        }
        used++;
    }
    if(in.fail()&&!in.eof()){
        valid=0;
    }
    in.close();
    for(i=0; i<MAX_ASSETS; i++){
        if(checked[i]){
            delete checked[i];
        }
    }
    return valid;
}

int asset_manager::save(){
    const char *target=data_file;
    const char *previous="ASOLD.TXT";
    if(integrity_error){
        return 0;
    }
    if(legacy_data_file){
        target="assets.txt";
    }
    ofstream out("ASTMP.TXT");
    int i;
    if(!out){
        return 0;
    }
    for(i=0; i<count; i++){
        items[i]->serialize(out);
    }
    out.close();
    if(!out.good()){
        remove("ASTMP.TXT");
        return 0;
    }
    if(!validate_file("ASTMP.TXT")){
        remove("ASTMP.TXT");
        return 0;
    }
    if(!install_file("ASTMP.TXT",target,previous)){
        remove("ASTMP.TXT");
        return 0;
    }
    remove(previous);
    safe_copy(data_file,target);
    legacy_data_file=0;
    return 1;
}

int asset_manager::audit(const char *id,const char *action,const char *oldv,const char *newv){
    ifstream old_log("audit.txt");
    ifstream legacy_log;
    ofstream out("AUTMP.TXT");
    char line[1200];
    if(!old_log){
        old_log.close();
        legacy_log.open("audit.log");
    }
    if(!out){
        return 0;
    }
    if(old_log||legacy_log){
        if(old_log){
            while(old_log.getline(line,1200)){
                out<<line<<endl;
                if(!out.good()){
                    old_log.close();
                    legacy_log.close();
                    out.close();
                    remove("AUTMP.TXT");
                    return 0;
                }
            }
            if(old_log.fail()&&!old_log.eof()){
                old_log.close();
                legacy_log.close();
                out.close();
                remove("AUTMP.TXT");
                return 0;
            }
        }
        else{
            while(legacy_log.getline(line,1200)){
                out<<line<<endl;
                if(!out.good()){
                    legacy_log.close();
                    out.close();
                    remove("AUTMP.TXT");
                    return 0;
                }
            }
            if(legacy_log.fail()&&!legacy_log.eof()){
                legacy_log.close();
                out.close();
                remove("AUTMP.TXT");
                return 0;
            }
        }
    }
    old_log.close();
    legacy_log.close();
    out<<id<<" | "<<action<<" | "<<oldv<<" -> "<<newv<<endl;
    out.close();
    if(!out.good()){
        remove("AUTMP.TXT");
        return 0;
    }
    if(!install_file("AUTMP.TXT","audit.txt","AUOLD.TXT")){
        remove("AUTMP.TXT");
        return 0;
    }
    remove("AUOLD.TXT");
    return 1;
}

int asset_manager::commit_change(asset *target,asset *before,const char *action,const char *old_value,const char *new_value){
    if(target==0||before==0){
        if(before){
            delete before;
        }
        return 0;
    }
    if(!save()){
        target->copy_from(before);
        delete before;
        return 0;
    }
    if(!audit(target->get_id(),action,old_value,new_value)){
        target->copy_from(before);
        if(!save()){
            cout<<"WARNING: operation rollback could not be persisted. Check the data file immediately."<<endl;
        }
        delete before;
        return 0;
    }
    delete before;
    return 1;
}

int asset_manager::register_asset(asset *a){
    int i;
    if(integrity_error||!a||count>=MAX_ASSETS||!strlen(a->get_id())||!strlen(a->get_name())||a->get_quantity()<1||find(a->get_id())){
        return 0;
    }
    if(a->get_physical()&&!strlen(a->get_serial())){
        return 0;
    }
    if(strcmp(a->get_category(),"Software")==0&&a->get_active()>a->get_quantity()){
        return 0;
    }
    if((strlen(a->get_expiry())&&!valid_date_field(a->get_expiry()))||(strlen(a->get_expected_return())&&!valid_date_field(a->get_expected_return()))||(strlen(a->get_next_maintenance())&&!valid_date_field(a->get_next_maintenance()))){
        return 0;
    }
    for(i=0; i<count; i++){
        if(a->get_physical()&&items[i]->get_physical()&&strlen(a->get_serial())&&strcmp(a->get_serial(),items[i]->get_serial())==0){
            return 0;
        }
    }
    items[count]=a;
    count++;
    if(!save()){
        count--;
        items[count]=0;
        return 0;
    }
    if(!audit(a->get_id(),"REGISTER","(none)",a->get_status())){
        count--;
        items[count]=0;
        if(!save()){
            cout<<"WARNING: registration rollback could not be persisted. Check the data file immediately."<<endl;
        }
        return 0;
    }
    return 1;
}

asset *asset_manager::find(const char *id){
    int i;
    for(i=0; i<count; i++){
        if(strcmp(items[i]->get_id(),id)==0){
            return items[i];
        }
    }
    return 0;
}

int asset_manager::serial_in_use(const char *serial){
    int i;
    if(serial==0||!strlen(serial)){
        return 0;
    }
    for(i=0; i<count; i++){
        if(items[i]->get_physical()&&strcmp(items[i]->get_serial(),serial)==0){
            return 1;
        }
    }
    return 0;
}

void asset_manager::list(){
    int i;
    if(count==0){
        cout<<"No assets are registered."<<endl;
        return;
    }
    cout<<"ID       | NAME           | TYPE       | STATUS     | DEPARTMENT | HOLDER/EXP"<<endl;
    cout<<"---------+----------------+------------+------------+------------+-------------"<<endl;
    for(i=0; i<count; i++){
        items[i]->show();
    }
    cout<<"Records: "<<count<<endl;
}

void asset_manager::search_name(const char *name){
    int i,found=0;
    if(name==0||!strlen(name)){
        cout<<"Enter a name fragment to search."<<endl;
        return;
    }
    for(i=0; i<count; i++){
        if(strstr(items[i]->get_name(),name)){
            if(found==0){
                cout<<"ID       | NAME           | TYPE       | STATUS     | DEPARTMENT | HOLDER/EXP"<<endl;
                cout<<"---------+----------------+------------+------------+------------+-------------"<<endl;
            }
            items[i]->show();
            found++;
        }
    }
    if(!found){
        cout<<"No matching assets found."<<endl;
    }
}

int asset_manager::details(const char *id){
    asset *a=find(id);
    if(!a){
        return 0;
    }
    a->show_details();
    return 1;
}

void asset_manager::filter(int mode,const char *value){
    int i,found=0;
    for(i=0; i<count; i++){
        int match=0;
        if(mode==1){
            match=strcmp(items[i]->get_category(),value)==0;
        }
        else if(mode==2){
            match=strcmp(items[i]->get_department(),value)==0;
        }
        else if(mode==3){
            match=strcmp(items[i]->get_status(),value)==0;
        }
        if(match){
            if(found==0){
                cout<<"ID       | NAME           | TYPE       | STATUS     | DEPARTMENT | HOLDER/EXP"<<endl;
                cout<<"---------+----------------+------------+------------+------------+-------------"<<endl;
            }
            items[i]->show();
            found++;
        }
    }
    if(!found){
        cout<<"No matching records."<<endl;
    }
}

int asset_manager::assign(const char *id,const char *who,const char *dept,const char *due){
    asset *a=find(id);
    asset *before;
    if(integrity_error||!a||!a->get_physical()||strcmp(a->get_status(),"Available")!=0||!who||!strlen(who)||!dept||!strlen(dept)||(due&&!valid_date_field(due))){
        return 0;
    }
    before=snapshot(a);
    if(!before){
        return 0;
    }
    a->set_holder(who);
    a->set_return(due);
    a->set_department(dept);
    a->add_assignment();
    a->set_status("Assigned");
    return commit_change(a,before,"ASSIGN","Available",who);
}

int asset_manager::return_asset(const char *id,const char *date){
    asset *a=find(id);
    asset *before;
    if(integrity_error||!a||!a->get_physical()||strcmp(a->get_status(),"Assigned")!=0||!date||!strlen(date)||!valid_date_field(date)){
        return 0;
    }
    before=snapshot(a);
    if(!before){
        return 0;
    }
    a->set_status("Available");
    a->set_holder("");
    a->set_return("");
    return commit_change(a,before,"RETURN","Assigned",date);
}

int asset_manager::maintain(const char *id,const char *next,const char *note,const char *condition){
    asset *a=find(id);
    asset *before;
    char condition_value[TEXT_SIZE];
    if(condition==0||!strlen(condition)){
        safe_copy(condition_value,"Unknown");
    }
    else{
        safe_copy(condition_value,condition);
    }
    if(integrity_error||!a||!a->get_physical()||strcmp(a->get_status(),"Assigned")==0||strcmp(a->get_status(),"Retired")==0||!note||!strlen(note)||(next&&strlen(next)&&!valid_date_field(next))){
        return 0;
    }
    before=snapshot(a);
    if(!before){
        return 0;
    }
    a->set_status("Maintenance");
    a->set_maintenance(next,condition_value);
    return commit_change(a,before,"MAINTENANCE",note,condition_value);
}

int asset_manager::complete_maintenance(const char *id){
    asset *a=find(id);
    asset *before;
    if(integrity_error||!a||!a->get_physical()||strcmp(a->get_status(),"Maintenance")!=0){
        return 0;
    }
    before=snapshot(a);
    if(!before){
        return 0;
    }
    a->set_status("Available");
    return commit_change(a,before,"MAINTENANCE_COMPLETE","Maintenance","Available");
}

int asset_manager::digital_change(const char *id,int on){
    asset *a=find(id);
    asset *before;
    char old_status[TEXT_SIZE];
    if(integrity_error||!a||a->get_physical()||(on!=0&&on!=1)||strcmp(a->get_status(),"Retired")==0){
        return 0;
    }
    before=snapshot(a);
    if(!before){
        return 0;
    }
    safe_copy(old_status,a->get_status());
    if(on){
        if(strcmp(a->get_category(),"Software")==0&&a->get_active()>=a->get_quantity()){
            return 0;
        }
        a->set_active(a->get_active()+1);
        a->set_status("Active");
    }
    else{
        if(a->get_active()<1){
            return 0;
        }
        a->set_active(a->get_active()-1);
        if(a->get_active()==0){
            a->set_status("Inactive");
        }
    }
    return commit_change(a,before,on?"ACTIVATE":"DEACTIVATE",old_status,a->get_status());
}

int asset_manager::retire(const char *id){
    asset *a=find(id);
    asset *before;
    char old_status[TEXT_SIZE];
    if(integrity_error||!a||strcmp(a->get_status(),"Retired")==0){
        return 0;
    }
    before=snapshot(a);
    if(!before){
        return 0;
    }
    safe_copy(old_status,a->get_status());
    a->set_status("Retired");
    return commit_change(a,before,"RETIRE",old_status,"Retired");
}

void asset_manager::alerts(const char *today){
    int i,n=0;
    for(i=0; i<count; i++){
        asset *a=items[i];
        if(strcmp(a->get_status(),"Assigned")==0&&strlen(a->get_expected_return())&&strcmp(a->get_expected_return(),today)<0){
            cout<<a->get_id()<<" overdue return "<<a->get_expected_return()<<endl;
            n++;
        }
        if(strlen(a->get_expiry())&&strcmp(a->get_expiry(),today)<=0&&strcmp(a->get_status(),"Retired")!=0){
            cout<<a->get_id()<<" expiry due/expired "<<a->get_expiry()<<endl;
            n++;
        }
        if(strlen(a->get_next_maintenance())&&strcmp(a->get_next_maintenance(),today)<=0){
            cout<<a->get_id()<<" maintenance due "<<a->get_next_maintenance()<<endl;
            n++;
        }
    }
    if(!n){
        cout<<"No alerts for or before "<<today<<endl;
    }
}

void asset_manager::report(){
    int i,physical=0,digital=0,available=0,assigned=0,maint=0,active=0,inactive=0,retired=0,allocations=0;
    for(i=0; i<count; i++){
        asset *a=items[i];
        if(a->get_physical()){
            physical++;
            if(strcmp(a->get_status(),"Available")==0) available++;
            else if(strcmp(a->get_status(),"Assigned")==0) assigned++;
            else if(strcmp(a->get_status(),"Maintenance")==0) maint++;
            else if(strcmp(a->get_status(),"Retired")==0) retired++;
        }
        else{
            digital++;
            allocations+=a->get_active();
            if(strcmp(a->get_status(),"Active")==0) active++;
            else if(strcmp(a->get_status(),"Inactive")==0) inactive++;
            else if(strcmp(a->get_status(),"Retired")==0) retired++;
        }
    }
    cout<<"Total assets: "<<count<<"\nPhysical assets: "<<physical<<"\nDigital assets: "<<digital<<endl;
    cout<<"Available: "<<available<<"\nAssigned: "<<assigned<<"\nUnder maintenance: "<<maint<<"\nRetired: "<<retired<<endl;
    cout<<"Active digital assets: "<<active<<"\nInactive digital assets: "<<inactive<<"\nActive allocations: "<<allocations<<endl;
}

void asset_manager::audit_history(){
    ifstream in("audit.txt");
    if(!in){
        in.close();
        in.clear();
        in.open("audit.log");
    }
    char line[400];
    int found=0;
    if(!in){
        cout<<"No audit history."<<endl;
        return;
    }
    while(in.getline(line,400)){
        cout<<line<<endl;
        found++;
    }
    if(found==0){
        cout<<"No audit history is available."<<endl;
    }
    in.close();
}

int asset_manager::size(){
    return count;
}

int asset_manager::data_locked(){
    return integrity_error;
}

const char *asset_manager::data_filename(){
    return data_file;
}

void asset_manager::disable_autosave(){
    save_on_destroy=0;
}
