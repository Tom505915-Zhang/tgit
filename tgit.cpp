#include <filesystem>
#include <fstream>
#include "hash.h"

using namespace std;
namespace fs = std::filesystem;

void init(){
    if(fs::exists(".tgit"))return;
    
    fs::create_directories(".tgit/refs/heads");
    fs::create_directory(".tgit/refs/tags");
    fs::create_directory(".tgit/objects");
    
	ofstream head(".tgit/HEAD");
	head<<"ref: refs/heads/main\n";
	
	ofstream config(".tgit/config");
	config<<"[core]\n";
	config<<"    bare = false\n";
}

string write_obj(string tag ,string data){
    string ctx=tag+" "+to_string(data.size())+'\0'+data;
    string id =sha256(ctx);
    string dir=".tgit/objects/"+id.substr(0,2);
    string file_name=id.substr(2);
    
    fs::create_directories(dir);
    
    string path=dir+'/'+file_name;
    
    if(fs::exists(path))return id;
    
    ofstream ctex(path,ios::binary);
   	ctex<<ctx;
   	
   	return id;
}

struct object{
    string type;
    string data;
};

object read_obj(const string& id){
    string path=".tgit/object"+id.substr(0,2)+id.substr(2);
    if(!fs::exists(path)) return {"",""};
    ifstream file(path,ios::binary);
    stringstream ss;ss<<file.rdbuf();
    string ctx=ss.str();
    
    size_t tloc=ctx.find(' '),sloc=ctx.find('\0');
    
    if(tloc==string::npos||sloc==string::npos||tloc>=sloc)return {"",""};
    
    string type=ctx.substr(0,tloc);
    string data=ctx.substr(sloc+1);
    
    if(sha256(ctx)==id&& data.size()== stoull(ctx.substr(tloc+1,sloc-1)))return {type,data};
	return {"",""};
}

map<string,string> read_index(){
    string ctx;
    map<string,string> ctxi;
    if(fs::exists(".tgit/index")){
        ifstream c(".tgit/index",ios::binary);
      	string line;
       	while(getline(c,line)){
           size_t hs=line.find(' ');
           if(hs==string::npos)continue;
           string hash=line.substr(0,hs);
           string data=line.substr(hs+1);
      	   ctxi[data]=hash;
       }
    }
    return ctxi;
}

void write_index(const map<string,string>& index){
    ofstream idx(".tgit/index",ios::binary);
    for(auto &p:index){
        idx<<p.second<<' '<<p.first<<'\n';
    }
}

void add(const string& path){
    map<string,string> index=read_index();
    ifstream file(path,ios::binary);
    if(!file)return;

    stringstream ss;
    ss<<file.rdbuf();
    string hash=write_obj("blob",ss.str());
    
    string key=fs::path(path).lexically_normal().generic_string();
    index[key]=hash;
    
    write_index(index);
}

string write_tree(){
    map<string,string> index=read_index();
    map<string,string> flr;
   	for(auto idx:index){
   		fs::path p(idx.first);
		string dir=p.parent_path().generic_string();
		flr[dir]+="blob "+idx.second+' '+p.filename().string()+'\n';
   	}
   	flr[""];
   	while(flr.size()>1){
   		string longest;
   		for(const auto& p:flr){
   			if(p.first.size()>longest.size())
   				longest=p.first;
   		}
   		fs::path p(longest);
   		string hash=write_obj("tree",flr[longest]);
   		string name=p.filename().generic_string();
   		
   		flr[p.parent_path()]+="tree "+hash+' '+name;
   		
   		flr.erase(longest);
   	}
   	return write_obj(flr[""]);
}

string commit(const string& message,const string& author){
    string root=write_tree();
    
    ifstream head(".tgit/HEAD");
    string ref;getline(head,ref);
    string branch_path=".tgit/"+ref.substr(5);
    
    string data="tree "+root+'\n';
    
    ifstream parent_file(branch_path);
    string parent;
    if(getline(parent_file,parent)&&!parent.empty()) data+="parent "+parent+'\n';
	
	data+="author "+author+'\n';
	data+="time "+to_string(time(nullptr))+'\n';
	data+='\n'+message;
	
	string id=write_obj("commit",data);
	ofstream branch(branch_path);
	branch<<id<<'\n';
	
	return id;
}

void log(){
	ifstream head(".tgit/HEAD");
	string ref;
	getline(head,ref);
	
	string branch_path=".tgit/"+ref.substr(5);
	
	ifstream branch(branch_path);
	string id;
	getline(branch,id);

	while(!id.empty()){
		object j=read_obj(id);
		if(j.type!="commit")break;

		stringstream ss(j.data);
		string data,hash;
		while(getline(ss,data)){
			if(data.empty())break;
			
			if(data.substr(0,7)!="parent ")continue;
			hash=data.substr(7);
			break;
		}

		cout<<"commit "<<id<<'\n';
		cout<<j.data<<"\n\n";
		
		id=hash;
	}
}
