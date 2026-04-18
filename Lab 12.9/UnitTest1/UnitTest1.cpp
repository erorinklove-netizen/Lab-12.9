#include "pch.h"
#include "CppUnitTest.h"
#include "D:\education\Lab 12.9\Lab 12.9.cpp" // Вкажи шлях до свого файлу

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestForLab12
{
    TEST_CLASS(BSTTests)
    {
    public:

        // Тест перевірки вставки та пошуку максимуму (Варіант 7)
        TEST_METHOD(TestFindMaxInorder)
        {
            Node* root = nullptr;

            // Створюємо дерево: 10, 5, 20, 15
            insert(root, 10, 'A');
            insert(root, 5, 'B');
            insert(root, 20, 'C');
            insert(root, 15, 'D');

            Node* maxNode = findMaxInorder(root);

            // Перевіряємо, чи повернуто правильний вузол
            Assert::IsNotNull(maxNode);
            Assert::AreEqual(20, maxNode->data);
            Assert::AreEqual('C', maxNode->info);

            clearTree(root);
        }

        // Тест видалення листка (Case 1)
        TEST_METHOD(TestDeleteLeafNode)
        {
            Node* root = nullptr;
            insert(root, 50, 'X');
            insert(root, 30, 'Y');

            deleteNode(root, 30); // Видаляємо листок

            Assert::IsNull(root->left); // Лівий нащадок має стати nullptr
            Assert::AreEqual(50, root->data);

            clearTree(root);
        }

        // Тест балансування
        TEST_METHOD(TestBalanceTree)
        {
            Node* root = nullptr;
            // Створюємо "вироджене" дерево (лінію)
            insert(root, 10, '1');
            insert(root, 20, '2');
            insert(root, 30, '3');

            // До балансування корінь - 10, а 20 і 30 йдуть вправо
            balanceTree(root);

            // Після балансування коренем має стати середній елемент (20)
            Assert::AreEqual(20, root->data);
            Assert::AreEqual(10, root->left->data);
            Assert::AreEqual(30, root->right->data);

            clearTree(root);
        }
    };
}