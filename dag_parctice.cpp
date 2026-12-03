#include<bits/stdc++.h>
#include<memory>
using namespace std;

struct Node{
    int id;
    string label;
    shared_ptr<Node> left;
    shared_ptr<Node> right;

    Node(int id,string label,shared_ptr<Node> left = nullptr,shared_ptr<Node> right = nullptr) : id(id),label(label),left(left),right(right) {}



};

class generator{
    private :
        int idcounter = 0;
        unordered_map<string,shared_ptr<Node>> nodeMap;
        unordered_map<string,shared_ptr<Node>> valueMap;

        shared_ptr<Node> getOrcreateLeaf(const string& name){
            if(nodeMap.find(name) == nodeMap.end()){
                nodeMap[name] = make_shared<Node>(idcounter++,name);

            }
            return nodeMap[name];
        }
        public:
            void addStatement(const string& target,const string& leftOp,const string& op,const string& rightOp){
                auto leftNode = getOrcreateLeaf(leftOp);
                auto rightNode = getOrcreateLeaf(rightOp);
                string valueKey = op + "_"+to_string(leftNode->id)+"_"+to_string(rightNode->id);
                shared_ptr<Node> targetNode;
                if(valueMap.find(valueKey)!=valueMap.end()){
                    targetNode = valueMap[valueKey];
                }else{
                    targetNode = make_shared<Node>(idcounter++,valueKey);
                    valueMap[valueKey] = targetNode;
                }
                nodeMap[target] = targetNode;
            }
};

