#include <fstream>
#include <sstream>
#include <windows.h>
#include <iostream>
#include <vector>
#include <map>

using namespace std;

class BTree {
    int numOfKeys; //количество ключей
    map<int, int> kV; //ключи и значения
  //  bool leaf;
    vector<string> children; //спосок потомков
    string name; //имя узла
    string parent; //имя родителя

public:
    static int id;
    BTree() {
        numOfKeys = 0;
        name = "";
    }

    void create(string path, string p) //создать новый узел
    {
        id++;
        stringstream ss;
        ss << path << "\\" << id << ".txt";
        numOfKeys = 0;
        name = ss.str();
        children.clear();
        kV.clear();
        parent = p;
    }

    void clearKeys()
    {
        kV.clear();
        numOfKeys = kV.size();
    }

    void clearChildren()
    {
        children.clear();
    }

    void setParent(string p) //изменить родителя
    {
        parent = p;
    }

    void addKey(int key, int value) //добавить ключ
    {
        kV[key] = value;
        numOfKeys = kV.size();
    }

    void addChildren(string child) //добавить потомка
    {
        children.push_back(child);
    }

    int get_numOfKeys() //получить количество узлов
    {
        return numOfKeys;
    }

    string getName() //получить имя узла
    {
        return name;
    }

    vector<string> getChildren() //получить всех потомков
    {
        return children;
    }

    map<int, int> getKeyVals() //получить все ключи и значения
    {
        return kV;
    }

    string getParent() //получить родителя узла
    {
        return parent;
    }

    int getVal(int key) //получить значение по ключу
    {
        if (kV.find(key) != kV.end())
            return kV[key];
        else
            return NULL;
    }

    string getNextChild(int key) //выбор потомка по ключу
    {
        map<int, int>::iterator it = kV.begin();
        int i = 0;
        while (it != kV.end() && (it->first) < key)
        {
            it++;
            i++;
        }
        return children[i];
    }

    bool isContain(int key) //проверить, что узел содержит ключ
    {
        if (kV.find(key) != kV.end())
        {
            return true;
        }
        return false;
    }

    bool isLeaf() //проверка, является ли листом
    {
        if (children.size() != 0)
            return false;
        else
            return true;
    }

    void delKey(int k) //удаление ключа из узла
    {
        map<int, int>::iterator it = kV.find(k);
        if (it != kV.end())
        {
            kV.erase(it);
            numOfKeys = kV.size();
        }
    }

    void delChild(string child) //удаление потомка
    {
        vector<string>::iterator it = children.begin();
        while (it != children.end() && (*it) != child)
        {
            it++;
        }
        children.erase(it);
    }

    void read(string filename) { //чтение данных из файла
        int k, v;
        string line;
        kV.clear();
        children.clear();
        parent = "";
        name = "";
        ifstream in1(filename, ios::binary);
        //in1.read((char*)&newN, sizeof(BTree));

        in1 >> name >> parent>>numOfKeys;
        for (int i = 0; i < numOfKeys; i++)
        {
            in1 >> k >> v;
            kV[k] = v;
        }
        while (!in1.eof())
        {
            in1 >> line;
            children.push_back(line);
        }
        numOfKeys = kV.size();
        in1.close();
    }

    void write() { //запись данных в файл
        ofstream out1(name, ios::binary | ios_base::out | ios_base::trunc);
        if (out1.is_open())
        {
            // out1.write((char*)this, sizeof(BTree));
            out1 << name << endl << parent<< endl<<numOfKeys;
            map<int, int>::iterator it = kV.begin();
            while (it != kV.end())
            {
                out1 << endl << it->first << endl << it->second;
                it++;
            }
            for (int i = 0; i < children.size(); i++)
            {
                out1 << endl << children[i];
            }
          //  vector<string>::iterator it1 = children.begin();
         //   while (it1 != children.end())
          //  {
          //      out1 << endl << *it1;
          //      it1++;
          //  }
        }
        out1.close();
    }
};

string splitNode(BTree* node, BTree* root, int t, string path) //разбиваем узел на два
{
    string parent = node->getParent();
    BTree newNode,child;
    map<int, int> KeyVal = node->getKeyVals();
    vector<string> children = node->getChildren();
    int k, v;
    int nC = children.size() / 2;
    newNode.create(path, node->getParent());
    node->clearKeys();
    node->clearChildren();
    //добаляем новый потомок справа
    //распределяем ключи между узлами
    map<int, int>::iterator it = KeyVal.begin();
    for (int i = 0; it != KeyVal.end(); it++, i++)
    {
        if (i < t - 1)
        {
            node->addKey(it->first, it->second);
        }
        else if (i > t - 1)
        {
            newNode.addKey(it->first, it->second);
        }
        else
        {
            k = it->first;
            v = it->second;
        }
    }
    //распределяем потомков между узлами
    for (int i = 0; i < children.size(); i++)
    {
        if (i < nC)
        {
            node->addChildren(children[i]);
        }
        else
        {
            newNode.addChildren(children[i]);
            child.read(children[i]);
            child.setParent(newNode.getName());
            child.write();
        }
    }
    
    //добавляем медианный ключ в родительский узел
    if (parent == "null") //разбили корень
    {
        root->create(path, "null"); //создаем новый корень
        root->addKey(k, v);
        root->addChildren(node->getName());
        root->addChildren(newNode.getName());
        root->write();
        parent = root->getName();
        node->setParent(parent);
        newNode.setParent(parent);
        newNode.write();
    }
    else
    {
        string nameN = newNode.getName();
        newNode.write();
        newNode.read(parent);
        if (newNode.getParent() != "null")
        {
            newNode.addKey(k, v);
            children = newNode.getChildren();
            newNode.clearChildren();
            for (int i = 0; i < children.size(); i++)
            {   
                newNode.addChildren(children[i]);
                if (children[i] == node->getName())
                {
                    newNode.addChildren(nameN);
                }
            }
            newNode.write();
        }
        else
        {
            root->addKey(k, v);
            children = root->getChildren();
            root->clearChildren();
            for (int i = 0; i < children.size(); i++)
            {
                root->addChildren(children[i]);
                if (children[i] == node->getName())
                {
                    root->addChildren(nameN);
                }
            }
            root->write();
        }
    }
    node->write();
    return parent;
}


string InsertNode(BTree* root, int key, int t, string path) //поиск позиции для нового ключа
{
    string nodeName;
    BTree node;
    node.read(root->getName()); //начинаем просмотр с узла
    nodeName = root->getName();
    if (node.get_numOfKeys() == 2 * t - 1) //узел полон
    {
        nodeName = splitNode(&node, root, t, path); //разбиваем узел
        node.read(nodeName);
    }
    while (!node.isLeaf() && !node.isContain(key))//пока узел не лист и не содержит ключ
    { 
        nodeName = node.getNextChild(key);
        node.read(nodeName);
        if (node.get_numOfKeys() == 2 * t - 1) //узел полон
        {
            nodeName = splitNode(&node, root, t, path); //разбиваем узел
            node.read(nodeName);
        }
    }
    if (node.isContain(key))
    {
        return "null"; //ключ уже есть, добавлять нельзя
    }
    else
    {
        return node.getName();
    }
}


string findNode(BTree* root, int key) //поиск узла, содержащего заданный ключ
{
    string nodeName;
    BTree node;
    if (root->getName() != "")
    {
        node.read(root->getName()); //начинаем просмотр с узла
        nodeName = root->getName();
        while (!node.isLeaf() && !node.isContain(key)) //пока узел не лист и не содержит ключ
        {
            nodeName = node.getNextChild(key);
            node.read(nodeName);
        }
        if (node.isContain(key))
        {
            return node.getName();
        }
    }
    return "null";
}

vector<int> deleteNode(string nodeName, BTree* root, int key, int t, string path) //удаляем узел
{
    BTree node;
    vector<int> res;
    node.read(nodeName);
    if (node.isLeaf()) //если удаляем из листа
    {
        if (node.getParent() == "null") //если удаляем из корня
        {
            res.push_back(key);
            res.push_back(root->getVal(key));
            root->delKey(key);
            root->write();
        }
        else
        {
            if (node.get_numOfKeys() > (t - 1)) //если узел может существовать после удаления
            {
                res.push_back(key);
                res.push_back(node.getVal(key));
                node.delKey(key);
                node.write();
            }
            else
            {
                //проверяем соседние узлы
                BTree neigh, parent;
                parent.read(node.getParent());
                vector<string> children = parent.getChildren();
                int i, nk1 = 0, nk2 = 0;
                bool n = false;
                for (i = 0; i < children.size() && children[i] != node.getName(); i++);
                if (i + 1 < children.size())
                {
                    neigh.read(children[i + 1]);
                    nk1 = neigh.get_numOfKeys();
                    if (neigh.get_numOfKeys() > t - 1)
                    {
                        n = true; //соседний узел найден
                    }
                }
                if (n == false && (i - 1) >= 0)
                {
                    neigh.read(children[i - 1]);
                    nk2 = neigh.get_numOfKeys();
                    if (neigh.get_numOfKeys() > t - 1)
                    {
                        n = true; //соседний узел найден
                    }
                }
                if (n == false) //соседний узел не найден, ищем узел для слияния
                {
                    if (nk1 != 0 && nk1 <= nk2) //выбираем для слияния узел, где меньше ключей
                    {
                        neigh.read(children[i + 1]);
                    }
                    else if (nk2 != 0 && nk2 < nk1)
                    {
                        neigh.read(children[i - 1]);
                    }
                }
                int kP, vP, kn, vn;
                map<int, int> Keys = neigh.getKeyVals();
                map<int, int>::iterator it = Keys.begin();
                map<int, int>::reverse_iterator itb = Keys.rbegin();
                if (it->first > key)
                {
                    kn = it->first;
                    vn = it->second;
                }
                else
                {
                    kn = itb->first;
                    vn = itb->second;
                }
                Keys = parent.getKeyVals();
                for (it = Keys.begin(); it != Keys.end() && !((it->first > kn && it->first < key) || (it->first < kn && it->first > key)); it++);
                if (it != Keys.end())
                {
                    kP = it->first;
                    vP = it->second;
                }
                if (n == true) //берем ключ из соседнего узла
                {
                    res.push_back(key);
                    res.push_back(node.getVal(key));
                    node.delKey(key);
                    node.addKey(kP, vP);
                    if (parent.getParent() != "null")
                    {
                        parent.delKey(kP);
                        parent.addKey(kn, vn);
                        parent.write();
                    }
                    else
                    {
                        root->delKey(kP);
                        root->addKey(kn, vn);
                        root->write();
                    }
                    neigh.delKey(kn); 
                    neigh.write();
                    node.write();
                }
                else //объединяем узлы
                {
                    BTree child;
                    if (kn > key) //удаляем правый узел
                    {
                        Keys = neigh.getKeyVals();
                        vector<string> children = neigh.getChildren();
                        for (it = Keys.begin(); it != Keys.end(); it++)
                        {
                            node.addKey(it->first, it->second);
                        }
                        for (int i = 0; i < children.size(); i++)
                        {
                            node.addChildren(children[i]);
                            child.read(children[i]);
                            child.setParent(node.getName());
                        }
                        if (parent.getParent() != "null")
                        {
                            parent.delChild(neigh.getName());
                            parent.delKey(kP);
                            parent.write();
                        }
                        else
                        {
                            root->delChild(neigh.getName());
                            root->delKey(kP);
                            root->write();
                        }
                        res.push_back(key);
                        res.push_back(node.getVal(key));
                        node.delKey(key);
                        node.addKey(kP, vP);
                        node.write();
                        
                    }
                    else //удаляем левый узел
                    {
                        Keys = node.getKeyVals();
                        vector<string> children = node.getChildren();
                        for (it = Keys.begin(); it != Keys.end(); it++)
                        {
                            neigh.addKey(it->first, it->second);
                        }
                        for (int i = 0; i < children.size(); i++)
                        {
                            neigh.addChildren(children[i]);
                            child.read(children[i]);
                            child.setParent(neigh.getName());
                        }
                        if (parent.getParent() != "null")
                        {
                            parent.delChild(node.getName());
                            parent.delKey(kP);
                            parent.write();
                        }
                        else
                        {
                            root->delChild(node.getName());
                            root->delKey(kP);
                            root->write();
                        }
                        res.push_back(key);
                        res.push_back(neigh.getVal(key));
                        neigh.delKey(key);
                        neigh.addKey(kP, vP);
                        neigh.write();
                        
                    }
                 //   deleteNode(parent.getName(), root, kP, t, path); //удаляем значение из родительского узла
                }
            }
        }
    }
    else
    {
        //ищем потомка, у которого больше t-1 элементов
        BTree child, child1;
        vector<string> children = node.getChildren();
        map<int, int> Keys = node.getKeyVals();
        map<int, int>::iterator it = Keys.begin();
        int i, k, v;
        bool n = false,leaf = false;
        int napr;
        for (i = 0; it != Keys.end() && it->first != key; it++, i++);
        if (i < children.size())
        {
            child.read(children[i]);
            if (child.isLeaf())
            {
                leaf = true;
            }
            if (child.get_numOfKeys() > t - 1)
            {
                n = true;
                napr = 1;
            }
        }
        if (n == false && (i + 1) < children.size())
        {
            child.read(children[i+1]);
            if (child.isLeaf())
            {
                leaf = true;
            }
            if (child.get_numOfKeys() > t - 1)
            {
                n = true;
                napr = 2;
            }
        }
        if (n == true)//нашли потомка
        {
            vector<string> chil;
            map<int, int> keyC;
            string next;
            while (!child.isLeaf())
            {
                chil = child.getChildren();
                if (napr == 1)
                {
                    next = chil[chil.size() - 1];
                }
                else
                {
                    next = chil[0];
                }
                child.read(next);
            }
            keyC = child.getKeyVals();
            if (napr == 1)
            {
                map<int, int>::reverse_iterator itcb = keyC.rbegin();
                k = itcb->first;
            }
            else
            {
                map<int, int>::iterator itc = keyC.begin();
                k = itc->first;
            }
            res = deleteNode(child.getName(), root, k, t, path);
            if (node.getParent() == "null") //удаляем из корня
            {
                root->delKey(key);
                root->addKey(res[0], res[1]);
                root->write();
            }
            else
            {
                node.delKey(key);
                node.addKey(res[0], res[1]);
                node.write();
            }
           /* Keys = child.getKeyVals();
            it = Keys.begin();
            map<int, int>::reverse_iterator itb = Keys.rbegin();
            if (it->first > key)
            {
                k = it->first;
            }
            else
            {
                k = itb->first;
            }
            res = deleteNode(child.getName(), root, k, t, path);
            if (node.getParent() == "null") //удаляем из корня
            {
                root->delKey(key);
                root->addKey(res[0], res[1]);
                root->write();
            }
            else
            {
                node.delKey(key);
                node.addKey(res[0], res[1]);
                node.write();
            }*/
        }
        else //нет подходящего потомка, то объединяем потомков
        {
            BTree child2,temp;
            if (i < children.size())
            {
                child.read(children[i]);
            }
            if (i+1 < children.size())
            {
                child2.read(children[i+1]);
            }
            Keys = child2.getKeyVals();
            for (it = Keys.begin(); it != Keys.end(); it++)
            {
                child.addKey(it->first, it->second);
            }
            children = child2.getChildren();
            for (i = 0; i < children.size(); i++)
            {
                child.addChildren(children[i]);
                temp.read(children[i]);
                temp.setParent(child.getName());
            }
            child.addKey(key, node.getVal(key));
            child.write();
            if (node.getParent() == "null") //если удаляем из корня
            {
                root->delChild(child2.getName());
                root->delKey(key);
                root->write();
                if (root->get_numOfKeys() == 0)//удалили все ключи, то меняем корень
                {
                    child.setParent("null");
                    child.write();
                    root->read(child.getName());
                }
            }
            else
            {
                node.delChild(child2.getName());
                node.delKey(key);
                node.write();
            }
            res = deleteNode(child.getName(), root, key, t, path);
        }
    }
    return res;
}

int BTree::id = 0;
int main(int argc, char** argv)
{
     stringstream convert(argv[1]);
   int t ;
    convert >> t;
    int key, value;
    bool ans;
    vector<int> res;
    BTree root, node; //корень и текущий узел
     convert<<argv[2];
    string path;
      convert >> path;
    wstring path_wstr(path.begin(), path.end());
    CreateDirectory(path_wstr.c_str(), NULL);
     convert << argv[3];
    string filenameIn;
     convert >> filenameIn;
    convert << argv[4];
    string filenameOut;
     convert >> filenameOut;
    string line, command, nodeName;
    ifstream in(filenameIn);
    ofstream out(filenameOut);
    if (in.is_open())
    {
        while (!in.eof())
        {
            in >> command;
            if (command == "insert")
            {
                in >> key;
                in >> value;
                if (root.getName() == "") //дерево не создано
                {
                    root.create(path, "null");
                    root.addKey(key, value);
                    root.write();
                    out << "true" << endl;
                }
                else
                {
                    nodeName = InsertNode(&root, key,t,path);
                    if (nodeName == "null")
                    {
                        out << "false" << endl;
                    }
                    else
                    {
                        if (nodeName == root.getName())
                        {
                            root.addKey(key, value);
                            root.write();
                        }
                        else
                        {
                            node.read(nodeName);
                            node.addKey(key, value);
                            node.write();
                        }
                        out << "true" << endl;
                    }
                }
            }
            else if (command == "delete")
            {
                in >> key;

                nodeName = findNode(&root, key);
                if (nodeName == "null")
                {
                    out << "null" << endl;
                }
                else
                {
                    res = deleteNode(nodeName, &root, key, t, path);
                    //node.read(nodeName);
                    //value = node.getVal(key);
                    out << res[1] << endl;
                }
            }
            else if (command == "find")
            {
                in >> key;
                nodeName = findNode(&root, key);
                if (nodeName == "null")
                {
                    out << "null" << endl;
                }
                else
                {
                    node.read(nodeName);
                    value = node.getVal(key);
                    out << value << endl;
                }
            }
        }
    }
    in.close();
    out.close();

}
