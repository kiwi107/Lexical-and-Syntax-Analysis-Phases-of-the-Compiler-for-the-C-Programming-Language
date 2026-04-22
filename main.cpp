#include "Parser.h"
#include "LexicalAnalysis.h"
#include <iostream>
#include <vector>
#include "parseTreeNode.h"
using namespace std;

// void visualize_parse_tree_aux(parseTreeNode *node, std::ostream &out)
// {
//     out << "  \"" << node->name << "\"" << (node->isTerminal ? "[fontcolor=\"red\"][color=\"red\"];\n" : ";\n");
//     for (auto &child : node->children)
//     {
//         bool child_has_children = !child->children.empty();
//         if (child->isTerminal || (!child->isTerminal && child_has_children))
//         {
//             out << "  \"" << node->name << "\" -> \"" << child->name << "\";\n";
//             visualize_parse_tree_aux(child, out);
//         }
//     }
// }

// void visualize_parse_tree(parseTreeNode *root)
// {
//     std::ofstream dot_file_out("parse_tree.dot", std::ios::trunc);
//     dot_file_out << "digraph G {\n";
//     visualize_parse_tree_aux(root, dot_file_out);
//     dot_file_out << "}";
//     dot_file_out.close();
//     system("dot -Tsvg ./parse_tree.dot -o parse_tree.svg");
//     system("parse_tree.svg");
// }

void visualize_parse_tree_aux(parseTreeNode *node, std::ostream &out, int &counter)
{
    std::string unique_name = node->name + "_" + std::to_string(counter);
    out << "  \"" << unique_name << "\"";
    out << " [label=\"" << node->name << "\"]"; // Add original node name as label
    out << (node->isTerminal ? "[fontcolor=\"red\"][color=\"red\"];\n" : ";\n");

    for (auto &child : node->children)
    {
        bool child_has_children = !child->children.empty();
        if (child->isTerminal || (!child->isTerminal && child_has_children))
        {
            std::string child_unique_name = child->name + "_" + std::to_string(counter + 1);
            out << "  \"" << unique_name << "\" -> \"" << child_unique_name << "\";\n";
            visualize_parse_tree_aux(child, out, ++counter);
        }
    }
}

void visualize_parse_tree(parseTreeNode *root)
{
    std::ofstream dot_file_out("parse_tree.dot", std::ios::trunc);

    dot_file_out << "digraph G {\n";
    int counter = 0;
    visualize_parse_tree_aux(root, dot_file_out, counter);
    dot_file_out << "}";
    dot_file_out.close();

    system("dot -Tsvg ./parse_tree.dot -o parse_tree.svg");
    system("start parse_tree.svg");
}

int main()
{
    LexicalAnalysis lex;
    string general_test = R"( 
                          int main()
                          {  
                          int x=2;
                          if (x>5) 
                          {
                            x=x+1;
                            }
                            else
                            {
                            x=x-1;
                            }
                          }
                          }
    
                           )";
    string if_test_2 = "if (x>5) { y=6; } else { y=7; }";
    string declaration = "int x=5;";
    string main_test = "int main() { int y=6; }";

    vector<LexicalAnalysis::Token> tokens = lex.getTokens(general_test);
    Parser parser(tokens);

    // for (auto token : tokens)
    // {
    //     cout << token.name << " " << token.type << endl;
    // }
    // parseTreeNode *block = parser.parseBlock();
   
    parseTreeNode *block = parser.parseEntryPoint();
    if (block == nullptr)
    {
        cout << parser.error << endl;
        return 0;
    }
    parser.tree->children.push_back(block);

    while (!parser.buffer.empty())
    {
        block = parser.parseEntryPoint();
        if (block == nullptr)
        {
            cout << parser.error << endl;
            break;
        }
        parser.tree->children.push_back(block);
    }
    visualize_parse_tree(parser.tree);
    return 0;
}
