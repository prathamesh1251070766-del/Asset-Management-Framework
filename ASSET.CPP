#include "ASSET.H"

static void copy_text(char *to,const char *from){
    if(from==0){
        from="";
    }
    strncpy(to,from,TEXT_SIZE-1);
    to[TEXT_SIZE-1]='\0';
}

static void print_column(const char *value,int width){
    char display[TEXT_SIZE];
    if((int)strlen(value)>width){
        strncpy(display,value,width-1);
        display[width-1]='~';
    }
    else{
        strncpy(display,value,width);
    }
    display[width]=0;
    cout<<setw(width)<<display;
}

asset::asset(){
    id[0]=name[0]=department[0]=location[0]=status[0]=description[0]=expiry[0]=holder[0]=expected_return[0]=serial[0]=vendor[0]=date[0]=next_maintenance[0]=condition[0]=category[0]='\0';
    cost=0;
    quantity=active_count=maintenance_count=assignment_count=criticality=0;
}

asset::~asset(){
}

void asset::set_data(const char *a,const char *b,const char *c,const char *d,const char *e,const char *f,const char *g,const char *h,const char *i,const char *j,const char *k,const char *l,const char *m,const char *n,const char *o,double p,int q,int r,int s,int t,int u){
    copy_text(id,a);
    copy_text(name,b);
    copy_text(department,c);
    copy_text(location,d);
    copy_text(status,e);
    copy_text(description,f);
    copy_text(expiry,g);
    copy_text(holder,h);
    copy_text(expected_return,i);
    copy_text(serial,j);
    copy_text(vendor,k);
    copy_text(date,l);
    copy_text(next_maintenance,m);
    copy_text(condition,n);
    copy_text(category,o);
    cost=p;
    quantity=q;
    active_count=r;
    maintenance_count=s;
    assignment_count=t;
    criticality=u;
}

void asset::serialize(ostream &o){
    o<<id<<'|'<<name<<'|'<<category<<'|'<<department<<'|'<<location<<'|'<<status<<'|'<<description<<'|'<<expiry<<'|'<<holder<<'|'<<expected_return<<'|'<<serial<<'|'<<vendor<<'|'<<date<<'|'<<next_maintenance<<'|'<<condition<<'|'<<cost<<'|'<<quantity<<'|'<<active_count<<'|'<<maintenance_count<<'|'<<assignment_count<<'|'<<criticality<<'\n';
}

int asset::deserialize(char *line){
    char *v[21];
    int i;
    char *p;
    v[0]=line;
    for(i=0; i<20; i++){
        p=strchr(v[i],'|');
        if(!p){
            return 0;
        }
        *p=0;
        v[i+1]=p+1;
    }
    if(strchr(v[20],'|')){
        return 0;
    }
    p=strchr(v[20],'\r');
    if(p){
        *p=0;
    }
    p=strchr(v[20],'\n');
    if(p){
        *p=0;
    }
    set_data(v[0],v[1],v[3],v[4],v[5],v[6],v[7],v[8],v[9],v[10],v[11],v[12],v[13],v[14],v[2],atof(v[15]),atoi(v[16]),atoi(v[17]),atoi(v[18]),atoi(v[19]),atoi(v[20]));
    return 1;
}

const char *asset::get_id(){
    return id;
}

const char *asset::get_name(){
    return name;
}

const char *asset::get_category(){
    return category;
}

const char *asset::get_serial(){
    return serial;
}

const char *asset::get_department(){
    return department;
}

const char *asset::get_status(){
    return status;
}

const char *asset::get_holder(){
    return holder;
}

const char *asset::get_expiry(){
    return expiry;
}

const char *asset::get_expected_return(){
    return expected_return;
}

const char *asset::get_next_maintenance(){
    return next_maintenance;
}

int asset::get_physical(){
    return is_physical();
}

int asset::get_active(){
    return active_count;
}

int asset::get_quantity(){
    return quantity;
}

int asset::get_maintenance_count(){
    return maintenance_count;
}

void asset::set_status(const char *v){
    copy_text(status,v);
}

void asset::set_holder(const char *v){
    copy_text(holder,v);
}

void asset::set_return(const char *v){
    copy_text(expected_return,v);
}

void asset::set_expiry(const char *v){
    copy_text(expiry,v);
}

void asset::set_department(const char *v){
    copy_text(department,v);
}

void asset::set_active(int v){
    active_count=v;
}

void asset::set_maintenance(const char *v,const char *c){
    copy_text(next_maintenance,v);
    copy_text(condition,c);
    maintenance_count++;
}

void asset::add_assignment(){
    assignment_count++;
}

void asset::copy_from(const asset *source){
    if(source==0){
        return;
    }
    copy_text(id,source->id);
    copy_text(name,source->name);
    copy_text(department,source->department);
    copy_text(location,source->location);
    copy_text(status,source->status);
    copy_text(description,source->description);
    copy_text(expiry,source->expiry);
    copy_text(holder,source->holder);
    copy_text(expected_return,source->expected_return);
    copy_text(serial,source->serial);
    copy_text(vendor,source->vendor);
    copy_text(date,source->date);
    copy_text(next_maintenance,source->next_maintenance);
    copy_text(condition,source->condition);
    copy_text(category,source->category);
    cost=source->cost;
    quantity=source->quantity;
    active_count=source->active_count;
    maintenance_count=source->maintenance_count;
    assignment_count=source->assignment_count;
    criticality=source->criticality;
}

static void detail_row(const char *label,const char *value){
    cout<<setiosflags(ios::left)<<setw(30)<<label;
    cout<<resetiosflags(ios::left)<<" | "<<value<<endl;
}

void asset::show_details(){
    detail_row("PARAMETER","VALUE");
    cout<<"------------------------------+--------------------------------\n";
    detail_row("ID",id);
    detail_row("Name",name);
    detail_row("Category",category);
    detail_row("Department",department);
    detail_row("Status",status);
    detail_row("Description",description);
    detail_row("Serial/reference",serial);
    detail_row("Vendor",vendor);
    detail_row("Registration/purchase date",date);
    detail_row("Expiry/warranty",expiry);
    detail_row("Custodian",holder);
    detail_row("Expected return",expected_return);
    detail_row("Next maintenance",next_maintenance);
    detail_row("Condition",condition);
    cout<<setiosflags(ios::left)<<setw(30)<<"Cost"<<resetiosflags(ios::left)<<" | "<<cost<<endl;
    cout<<setiosflags(ios::left)<<setw(30)<<"Quantity"<<resetiosflags(ios::left)<<" | "<<quantity<<endl;
    cout<<setiosflags(ios::left)<<setw(30)<<"Active count"<<resetiosflags(ios::left)<<" | "<<active_count<<endl;
    cout<<setiosflags(ios::left)<<setw(30)<<"Maintenance count"<<resetiosflags(ios::left)<<" | "<<maintenance_count<<endl;
    cout<<setiosflags(ios::left)<<setw(30)<<"Assignment count"<<resetiosflags(ios::left)<<" | "<<assignment_count<<endl;
    cout<<setiosflags(ios::left)<<setw(30)<<"Criticality"<<resetiosflags(ios::left)<<" | "<<criticality<<endl;
}

int physical_asset::is_physical(){
    return 1;
}

int digital_asset::is_physical(){
    return 0;
}

void physical_asset::show(){
    print_column(id,8);
    cout<<" | ";
    print_column(name,14);
    cout<<" | ";
    print_column(category,10);
    cout<<" | ";
    print_column(status,10);
    cout<<" | ";
    print_column(department,10);
    cout<<" | ";
    print_column(holder,12);
    cout<<endl;
}

void digital_asset::show(){
    print_column(id,8);
    cout<<" | ";
    print_column(name,14);
    cout<<" | ";
    print_column(category,10);
    cout<<" | ";
    print_column(status,10);
    cout<<" | ";
    print_column(department,10);
    cout<<" | ";
    print_column(expiry,12);
    cout<<endl;
}

laptop::laptop(){
    copy_text(category,"Laptop");
}

printer::printer(){
    copy_text(category,"Printer");
}

projector::projector(){
    copy_text(category,"Projector");
}

vehicle::vehicle(){
    copy_text(category,"Vehicle");
}

software_licence::software_licence(){
    copy_text(category,"Software");
}

cloud_subscription::cloud_subscription(){
    copy_text(category,"Cloud");
}

domain_registration::domain_registration(){
    copy_text(category,"Domain");
}
