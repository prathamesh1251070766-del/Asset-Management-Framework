#include "ASSETMG.H"
#include <conio.h>
#include <stdlib.h>
#include <ctype.h>

static int input_ended=0;

static void print_option_pair(const char *first,const char *second){
    int i;
    cout<<first;
    for(i=strlen(first); i<30; i++){
        cout<<" ";
    }
    cout<<second<<endl;
}

static void screen_title(const char *title){
    clrscr();
    cout<<setw(53)<<"ASSET MANAGEMENT FRAMEWORK"<<endl;
    cout<<"============================================================\n";
    cout<<title<<"\n";
    cout<<"------------------------------------------------------------\n\n";
}

static int read_text(const char *prompt,char *buf,int maxlen){
    buf[0]=0;
    if(input_ended){
        return 0;
    }
    while(1){
        cout<<prompt;
        cin.getline(buf,maxlen);
        if(!cin.fail()){
            return 1;
        }
        if(cin.eof()){
            input_ended=1;
            buf[0]=0;
            return 0;
        }
        cin.clear();
        cin.ignore(32767,'\n');
        buf[0]=0;
        cout<<"Input too long. Please try again.\n";
    }
}

static void clean_text(char *text){
    int i,start=0,end;
    char cleaned[TEXT_SIZE];
    for(i=0; text[i]&&i<TEXT_SIZE-1; i++){
        cleaned[i]=text[i];
        if(cleaned[i]=='|'||cleaned[i]=='\n'||cleaned[i]=='\r'){
            cleaned[i]=' ';
        }
    }
    cleaned[i]=0;
    while(cleaned[start]==' '||cleaned[start]=='\t'){
        start++;
    }
    end=strlen(cleaned);
    while(end>start&&(cleaned[end-1]==' '||cleaned[end-1]=='\t')){
        end--;
    }
    cleaned[end]=0;
    strcpy(text,cleaned+start);
}

static int read_choice(int minimum,int maximum){
    char input[16];
    int i,value=0,digit;
    if(!read_text("Choice: ",input,16)){
        return -1;
    }
    clean_text(input);
    if(input[0]==0){
        return 0;
    }
    for(i=0; input[i]; i++){
        if(!isdigit(input[i])){
            return 0;
        }
        digit=input[i]-'0';
        if(value>(maximum-digit)/10){
            return 0;
        }
        value=value*10+digit;
    }
    if(value<minimum||value>maximum){
        return 0;
    }
    return value;
}

static int confirm(const char *prompt){
    char answer[8];
    while(!input_ended){
        if(!read_text(prompt,answer,8)){
            return 0;
        }
        clean_text(answer);
        if(answer[0]&&answer[1]==0){
            if(toupper(answer[0])=='Y'){
                return 1;
            }
            if(toupper(answer[0])=='N'){
                return 0;
            }
        }
        cout<<"Enter Y or N. No action was taken.\n";
    }
    return 0;
}

static void pause_screen(){
    if(!input_ended){
        cout<<"\n[Press any key to continue]";
        getch();
    }
}

static int valid_date(const char *text){
    int i,year,month,day,days;
    if(strlen(text)==0){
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

static int parse_positive_int(const char *text,int *value){
    int i,result=0,digit;
    if(text[0]==0){
        return 0;
    }
    for(i=0; text[i]; i++){
        if(!isdigit(text[i])){
            return 0;
        }
        digit=text[i]-'0';
        if(result>(32767-digit)/10){
            return 0;
        }
        result=result*10+digit;
    }
    if(result<1){
        return 0;
    }
    *value=result;
    return 1;
}

static int parse_optional_cost(const char *text,double *value){
    int i,digits=0,decimal=0;
    double result=0.0,place=0.1;
    if(text[0]==0){
        *value=0.0;
        return 1;
    }
    for(i=0; text[i]; i++){
        if(text[i]=='.'&&!decimal){
            decimal=1;
        }
        else if(isdigit(text[i])){
            digits++;
            if(decimal){
                result+=(text[i]-'0')*place;
                place*=0.1;
            }
            else{
                result=result*10.0+(text[i]-'0');
            }
            if(result>999999999.0){
                return 0;
            }
        }
        else{
            return 0;
        }
    }
    if(digits==0){
        return 0;
    }
    *value=result;
    return 1;
}

static void register_screen(asset_manager &manager){
    char id[TEXT_SIZE],name[TEXT_SIZE];
    char status[TEXT_SIZE],description[TEXT_SIZE],expiry[TEXT_SIZE],serial[TEXT_SIZE];
    char vendor[TEXT_SIZE],purchase_date[TEXT_SIZE],maintenance_date[TEXT_SIZE];
    char condition[TEXT_SIZE],number_text[TEXT_SIZE],cost_text[TEXT_SIZE];
    int type,quantity=1,active=0,maintenance_count=0,assignment_count=0,criticality=1;
    double cost=0.0;
    asset *record=0;

    id[0]=name[0]=description[0]=expiry[0]=serial[0]=0;
    vendor[0]=purchase_date[0]=maintenance_date[0]=number_text[0]=cost_text[0]=0;
    condition[0]=0;
    screen_title("Register asset");
    if(manager.data_locked()){
        cout<<"Registration is disabled because the asset text file failed validation. It was not changed.\n";
        pause_screen();
        return;
    }
    print_option_pair("1. Laptop","2. Printer");
    print_option_pair("3. Projector","4. Vehicle");
    print_option_pair("5. Software licence","6. Cloud subscription");
    cout<<"7. Domain registration\n\n";
    type=read_choice(1,7);
    if(type<1){
        cout<<"Invalid asset type. Registration cancelled.\n";
        pause_screen();
        return;
    }
    switch(type){
        case 1:
            record=new laptop;
            break;
        case 2:
            record=new printer;
            break;
        case 3:
            record=new projector;
            break;
        case 4:
            record=new vehicle;
            break;
        case 5:
            record=new software_licence;
            break;
        case 6:
            record=new cloud_subscription;
            break;
        case 7:
            record=new domain_registration;
            break;
    }
    if(record==0){
        cout<<"Could not create the selected asset type.\n";
        pause_screen();
        return;
    }

    cout<<"\nRequired information\n";
    if(!read_text("Asset ID: ",id,TEXT_SIZE)||!read_text("Asset name/model: ",name,TEXT_SIZE)){
        delete record;
        return;
    }
    if(record->get_physical()){
        if(!read_text("Serial number (required): ",serial,TEXT_SIZE)){
            delete record;
            return;
        }
    }
    else if(type==5){
        if(!read_text("Licence quantity (required): ",number_text,TEXT_SIZE)||!parse_positive_int(number_text,&quantity)){
            cout<<"Quantity must be a whole number from 1 to 32767.\n";
            delete record;
            pause_screen();
            return;
        }
    }

    cout<<"\nOptional information (press Enter to skip)\n";
    if(record->get_physical()){
        if(!read_text("Condition (optional): ",condition,TEXT_SIZE)){
            delete record;
            return;
        }
        if(condition[0]==0){
            strcpy(condition,"Unknown");
        }
        if(!read_text("Purchase cost (optional): ",cost_text,TEXT_SIZE)){
            delete record;
            return;
        }
        if(!parse_optional_cost(cost_text,&cost)){
            cout<<"Enter a non-negative cost, or leave it blank.\n";
            delete record;
            pause_screen();
            return;
        }
        if(confirm("Enter manufacturer, dates and description? (Y/N): ")){
            if(!read_text("Manufacturer (optional): ",vendor,TEXT_SIZE)||!read_text("Purchase date YYYY-MM-DD (optional): ",purchase_date,TEXT_SIZE)||!read_text("Next maintenance YYYY-MM-DD (optional): ",maintenance_date,TEXT_SIZE)||!read_text("Warranty expiry YYYY-MM-DD (optional): ",expiry,TEXT_SIZE)||!read_text("Description (optional): ",description,TEXT_SIZE)){
                delete record;
                return;
            }
        }
    }
    else{
        strcpy(status,"Inactive");
        strcpy(condition,"N/A");
        if(!read_text("Expiry/renewal date YYYY-MM-DD (optional): ",expiry,TEXT_SIZE)){
            delete record;
            return;
        }
        if(confirm("Enter provider/reference and description? (Y/N): ")){
            if(!read_text("Provider/reference (optional): ",vendor,TEXT_SIZE)||!read_text("Description (optional): ",description,TEXT_SIZE)){
                delete record;
                return;
            }
        }
    }

    clean_text(id);
    clean_text(name);
    clean_text(description);
    clean_text(expiry);
    clean_text(serial);
    clean_text(vendor);
    clean_text(purchase_date);
    clean_text(maintenance_date);
    clean_text(condition);
    clean_text(cost_text);
    clean_text(number_text);
    if(id[0]==0||name[0]==0||(record->get_physical()&&serial[0]==0)){
        cout<<"Asset ID and name are required; physical assets also require a serial number. Nothing was saved.\n";
        delete record;
        pause_screen();
        return;
    }
    if((purchase_date[0]&&!valid_date(purchase_date))||(maintenance_date[0]&&!valid_date(maintenance_date))||(expiry[0]&&!valid_date(expiry))){
        cout<<"A date is invalid. Use a real calendar date in YYYY-MM-DD format.\n";
        delete record;
        pause_screen();
        return;
    }
    if(record->get_physical()){
        strcpy(status,"Available");
    }
    record->set_data(id,name,"","",status,description,expiry,"","",serial,vendor,purchase_date,maintenance_date,condition,record->get_category(),cost,quantity,active,maintenance_count,assignment_count,criticality);

    screen_title("Review registration");
    cout<<"ID: "<<id<<"\n";
    cout<<"Name: "<<name<<"\n";
    cout<<"Type: "<<record->get_category()<<"\n";
    cout<<"Status: "<<status<<"\n";
    if(record->get_physical()){
        cout<<"Serial: "<<serial<<"\n";
    }
    else if(type==5){
        cout<<"Licence quantity: "<<quantity<<"\n";
    }
    if(!confirm("Save this asset? (Y/N): ")){
        cout<<"Registration cancelled.\n";
        delete record;
        pause_screen();
        return;
    }
    if(manager.data_locked()){
        cout<<"\nRegistration blocked: the asset text file failed validation and was left unchanged.\n";
        delete record;
    }
    else if(manager.find(id)){
        cout<<"\nRegistration failed: this asset ID is already in use.\n";
        delete record;
    }
    else if(record->get_physical()&&manager.serial_in_use(serial)){
        cout<<"\nRegistration failed: this physical serial number is already in use.\n";
        delete record;
    }
    else if(manager.register_asset(record)){
        cout<<"\nAsset saved successfully.\n";
    }
    else{
        cout<<"\nSave failed (asset or audit file). No new record was committed. Check the current folder and available space.\n";
        delete record;
    }
    pause_screen();
}

static void browse_screen(asset_manager &manager){
    screen_title("Browse assets");
    manager.list();
    pause_screen();
}

static void search_name_screen(asset_manager &manager){
    char query[TEXT_SIZE];
    screen_title("Search by name");
    if(read_text("Name contains: ",query,TEXT_SIZE)){
        clean_text(query);
        manager.search_name(query);
    }
    pause_screen();
}

static void search_id_screen(asset_manager &manager){
    char id[TEXT_SIZE];
    screen_title("Search by ID / asset details");
    if(read_text("Asset ID: ",id,TEXT_SIZE)){
        clean_text(id);
        if(!manager.details(id)){
            cout<<"No asset found with that ID.\n";
        }
    }
    pause_screen();
}

static void filter_screen(asset_manager &manager){
    char value[TEXT_SIZE];
    int type;
    screen_title("Filter assets");
    cout<<"1. Category\n2. Department\n3. Status\n\n";
    type=read_choice(1,3);
    if(type<1){
        cout<<"Invalid filter.\n";
        pause_screen();
        return;
    }
    if(read_text("Exact value: ",value,TEXT_SIZE)){
        clean_text(value);
        manager.filter(type,value);
    }
    pause_screen();
}

static void retire_screen(asset_manager &manager){
    char id[TEXT_SIZE];
    screen_title("Retire asset");
    if(!read_text("Asset ID: ",id,TEXT_SIZE)){
        return;
    }
    clean_text(id);
    if(confirm("Retire this asset? It will remain in the records. (Y/N): ")){
        if(manager.retire(id)){
            cout<<"Asset retired and saved.\n";
        }
        else{
            cout<<"Retirement failed; no success was recorded.\n";
        }
    }
    else{
        cout<<"No changes made.\n";
    }
    pause_screen();
}

static void asset_menu(asset_manager &manager){
    int choice;
    while(!input_ended){
        screen_title("Asset management");
        cout<<"1. Register asset\n2. Browse assets\n3. Search by name\n";
        cout<<"4. Search by ID / view details\n5. Filter assets\n6. Retire asset\n7. Back\n\n";
        choice=read_choice(1,7);
        if(input_ended){
            return;
        }
        switch(choice){
            case 1:
                register_screen(manager);
                break;
            case 2:
                browse_screen(manager);
                break;
            case 3:
                search_name_screen(manager);
                break;
            case 4:
                search_id_screen(manager);
                break;
            case 5:
                filter_screen(manager);
                break;
            case 6:
                retire_screen(manager);
                break;
            case 7:
                return;
            default:
                cout<<"Invalid choice. Select 1-7.\n";
                pause_screen();
        }
    }
}

static void physical_menu(asset_manager &manager){
    int choice;
    char id[TEXT_SIZE],holder[TEXT_SIZE],department[TEXT_SIZE],date[TEXT_SIZE];
    asset *selected;
    while(!input_ended){
        screen_title("Physical asset operations");
        cout<<"1. Assign asset\n2. Return asset\n3. Back\n\n";
        choice=read_choice(1,3);
        if(input_ended){
            return;
        }
        if(choice==1){
            screen_title("Assign physical asset");
            if(read_text("Asset ID: ",id,TEXT_SIZE)){
                clean_text(id);
                selected=manager.find(id);
                if(id[0]==0){
                    cout<<"Enter an asset ID.\n";
                }
                else if(!selected||!selected->get_physical()){
                    cout<<"Physical asset not found. No assignment was started.\n";
                }
                else if(strcmp(selected->get_status(),"Available")!=0){
                    cout<<"This asset is not available. No employee details were requested.\n";
                }
                else{
                    if(read_text("Employee/custodian: ",holder,TEXT_SIZE)&&read_text("Department: ",department,TEXT_SIZE)&&read_text("Expected return YYYY-MM-DD (optional): ",date,TEXT_SIZE)){
                        clean_text(holder);
                        clean_text(department);
                        clean_text(date);
                        if(holder[0]==0||department[0]==0){
                            cout<<"Custodian and department are required.\n";
                        }
                        else if(!valid_date(date)){
                            cout<<"Invalid expected return date. Use YYYY-MM-DD.\n";
                        }
                        else if(manager.assign(id,holder,department,date)){
                            cout<<"Asset assigned and saved.\n";
                        }
                        else{
                            cout<<"Assignment failed. No assignment was saved.\n";
                        }
                    }
                }
                pause_screen();
            }
        }
        else if(choice==2){
            screen_title("Return physical asset");
            if(read_text("Asset ID: ",id,TEXT_SIZE)&&read_text("Return date YYYY-MM-DD: ",date,TEXT_SIZE)){
                clean_text(id);
                clean_text(date);
                if(id[0]==0||date[0]==0||!valid_date(date)){
                    cout<<"Enter an asset ID and a valid return date.\n";
                }
                else if(manager.return_asset(id,date)){
                    cout<<"Asset returned and saved.\n";
                }
                else{
                    cout<<"Return failed; verify that the asset is assigned.\n";
                }
                pause_screen();
            }
        }
        else if(choice==3){
            return;
        }
        else{
            cout<<"Invalid choice. Select 1-3.\n";
            pause_screen();
        }
    }
}

static void digital_menu(asset_manager &manager){
    int choice;
    char id[TEXT_SIZE];
    while(!input_ended){
        screen_title("Digital asset operations");
        cout<<"1. Activate digital asset\n2. Deactivate digital asset\n3. Back\n\n";
        choice=read_choice(1,3);
        if(input_ended){
            return;
        }
        if(choice==1||choice==2){
            screen_title(choice==1?"Activate digital asset":"Deactivate digital asset");
            if(read_text("Asset ID: ",id,TEXT_SIZE)){
                clean_text(id);
                if(manager.digital_change(id,choice==1)){
                    cout<<"Digital asset status saved.\n";
                }
                else{
                    cout<<"Operation failed. Check the asset status and licence quantity.\n";
                }
                pause_screen();
            }
        }
        else if(choice==3){
            return;
        }
        else{
            cout<<"Invalid choice. Select 1-3.\n";
            pause_screen();
        }
    }
}

static void maintenance_menu(asset_manager &manager){
    int choice;
    char id[TEXT_SIZE],date[TEXT_SIZE],description[TEXT_SIZE],condition[TEXT_SIZE];
    while(!input_ended){
        screen_title("Maintenance and alerts");
        cout<<"1. Record maintenance / start service\n2. Complete maintenance\n";
        cout<<"3. View alerts\n4. Back\n\n";
        choice=read_choice(1,4);
        if(input_ended){
            return;
        }
        if(choice==1){
            screen_title("Record maintenance");
            if(read_text("Asset ID: ",id,TEXT_SIZE)&&read_text("Next maintenance YYYY-MM-DD (optional): ",date,TEXT_SIZE)&&read_text("Work description: ",description,TEXT_SIZE)&&read_text("Condition after work (optional): ",condition,TEXT_SIZE)){
                clean_text(id);
                clean_text(date);
                clean_text(description);
                clean_text(condition);
                if(condition[0]==0){
                    strcpy(condition,"Unknown");
                }
                if(id[0]==0||description[0]==0||!valid_date(date)){
                    cout<<"Enter an asset ID, work description and a valid maintenance date.\n";
                }
                else if(manager.maintain(id,date,description,condition)){
                    cout<<"Maintenance recorded. Complete it when the asset is ready.\n";
                }
                else{
                    cout<<"Maintenance could not be recorded.\n";
                }
                pause_screen();
            }
        }
        else if(choice==2){
            screen_title("Complete maintenance");
            if(read_text("Asset ID: ",id,TEXT_SIZE)){
                clean_text(id);
                if(manager.complete_maintenance(id)){
                    cout<<"Maintenance completed; asset is available again.\n";
                }
                else{
                    cout<<"Could not complete maintenance for that asset.\n";
                }
                pause_screen();
            }
        }
        else if(choice==3){
            screen_title("Alerts");
            if(read_text("Today YYYY-MM-DD: ",date,TEXT_SIZE)){
                clean_text(date);
                if(valid_date(date)&&date[0]){
                    manager.alerts(date);
                }
                else{
                    cout<<"Enter a valid date in YYYY-MM-DD format.\n";
                }
                pause_screen();
            }
        }
        else if(choice==4){
            return;
        }
        else{
            cout<<"Invalid choice. Select 1-4.\n";
            pause_screen();
        }
    }
}

static void reports_menu(asset_manager &manager){
    int choice;
    while(!input_ended){
        screen_title("Reports and records");
        cout<<"1. Report\n2. Audit history\n3. Back\n\n";
        choice=read_choice(1,3);
        if(input_ended){
            return;
        }
        if(choice==1){
            screen_title("Asset summary report");
            manager.report();
            pause_screen();
        }
        else if(choice==2){
            screen_title("Audit history");
            manager.audit_history();
            pause_screen();
        }
        else if(choice==3){
            return;
        }
        else{
            cout<<"Invalid choice. Select 1-3.\n";
            pause_screen();
        }
    }
}

static void save_records_screen(asset_manager &manager){
    screen_title("Save records");
    if(manager.data_locked()){
        cout<<"Saving is disabled because the asset text file failed validation. It was not changed.\n";
    }
    else if(manager.save()){
        cout<<manager.size()<<" records saved to "<<manager.data_filename()<<". Loaded records are included.\n";
    }
    else{
        cout<<"Save failed. Check the current folder, file permissions and available space.\n";
    }
    pause_screen();
}

int main(){
    asset_manager manager;
    int choice;
    while(!input_ended){
        screen_title("Main menu");
        if(manager.data_locked()){
            cout<<"WARNING: "<<manager.data_filename()<<" failed validation. Records were not loaded; saving is disabled.\n\n";
        }
        else{
            cout<<"Records loaded from "<<manager.data_filename()<<" in the current folder: "<<manager.size()<<"\n\n";
        }
        cout<<"1. Asset management\n2. Physical asset operations\n";
        cout<<"3. Digital asset operations\n4. Maintenance and alerts\n";
        cout<<"5. Reports and records\n6. Save records\n7. Exit\n\n";
        choice=read_choice(1,7);
        if(input_ended){
            break;
        }
        if(choice==1){
            asset_menu(manager);
        }
        else if(choice==2){
            physical_menu(manager);
        }
        else if(choice==3){
            digital_menu(manager);
        }
        else if(choice==4){
            maintenance_menu(manager);
        }
        else if(choice==5){
            reports_menu(manager);
        }
        else if(choice==6){
            save_records_screen(manager);
        }
        else if(choice==7){
            screen_title("Exit");
            if(manager.save()){
                manager.disable_autosave();
                cout<<"Data saved. Goodbye.\n";
                break;
            }
            if(confirm("Save failed. Exit without saving? (Y/N): ")){
                manager.disable_autosave();
                cout<<"Exiting without saving new changes.\n";
                break;
            }
            cout<<"Return to the main menu and retry.\n";
            pause_screen();
        }
        else{
            cout<<"Invalid choice. Select 1-7.\n";
            pause_screen();
        }
    }
    return 0;
}
