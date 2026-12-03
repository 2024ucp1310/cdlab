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
        unordered_map<string,shared_ptr<Node>> valueTable;

        shared_ptr<Node> getOrcreateLeafNode(const string& name){
            if (nodeMap.find(name) == nodeMap.end()) {
            nodeMap[name] = make_shared<Node>(idcounter++, name);
        }
            return nodeMap[name];
        }
    public :
        void addStatement(const string& target, const string& leftOp, const string& op, const string& rightOp) {
        auto leftNode = getOrcreateLeafNode(leftOp);
        auto rightNode = getOrcreateLeafNode(rightOp);

        string valueKey = op + "_" + to_string(leftNode->id) + "_" + to_string(rightNode->id);

        shared_ptr<Node> targetNode;

        if (valueTable.find(valueKey) != valueTable.end()) {
            targetNode = valueTable[valueKey];
        } else {
            targetNode = make_shared<Node>(idcounter++, op, leftNode, rightNode);
            valueTable[valueKey] = targetNode;
        }

        nodeMap[target] = targetNode;
    }

    void printDAG() {
        for (const auto& pair : valueTable) {
            auto node = pair.second;
            cout << "Node ID " << node->id << " [Label: '" << node->label << "'] -> ";
            cout << "Left Child ID: " << node->left->id << " ('" << node->left->label << "'), ";
            cout << "Right Child ID: " << node->right->id << " ('" << node->right->label << "')\n";
        }
    }

};

int main() {
    generator dag;

    dag.addStatement("t1", "a", "+", "b");
    dag.addStatement("t2", "c", "*", "d");
    dag.addStatement("t3", "a", "+", "b");
    dag.addStatement("t4", "t2", "+", "t3");

    dag.printDAG();

    return 0;
}
