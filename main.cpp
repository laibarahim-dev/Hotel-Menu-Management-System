#include "raylib.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

struct Item
{
    std::string name;
    std::string category;
    float price;
    bool available;
};

struct OrderLine
{
    int itemIndex;
    int quantity;
};

const Color BG{248, 245, 239, 255};
const Color DARK{55, 39, 31, 255};
const Color APP_GOLD{174, 120, 72, 255};
const Color SAGE{111, 132, 91, 255};
const Color PANEL{255, 253, 249, 255};
const Color LINE{215, 204, 187, 255};
const Color MUTED{130, 115, 99, 255};
const Color APP_RED{170, 75, 65, 255};

const char* categories[] = {"All", "Pizza", "Cakes", "Pasta", "Rice"};

std::vector<Item> loadItems()
{
    std::vector<Item> items;
    std::ifstream file("menu.txt");
    Item item;
    int available;

    while (file >> std::quoted(item.name)
                >> std::quoted(item.category)
                >> item.price
                >> available)
    {
        item.available = available != 0;
        items.push_back(item);
    }

    if (items.empty())
    {
        items = {
            {"Margherita Pizza", "Pizza", 12.50f, true},
            {"Chocolate Cake", "Cakes", 6.00f, true},
            {"Alfredo Pasta", "Pasta", 13.75f, true},
            {"Chicken Rice", "Rice", 11.00f, true}
        };
    }

    return items;
}

bool saveItems(const std::vector<Item>& items)
{
    std::ofstream file("menu.txt");
    if (!file)
        return false;

    for (const Item& item : items)
    {
        file << std::quoted(item.name) << ' '
             << std::quoted(item.category) << ' '
             << item.price << ' '
             << (item.available ? 1 : 0) << '\n';
    }

    return static_cast<bool>(file);
}

bool mouseOver(Rectangle rectangle)
{
    return CheckCollisionPointRec(GetMousePosition(), rectangle);
}

void drawText(const std::string& text, int x, int y, int size, Color color)
{
    DrawText(text.c_str(), x, y, size, color);
}

void drawButton(Rectangle rectangle, const char* text, bool active = false)
{
    DrawRectangleRec(rectangle, active ? APP_GOLD : PANEL);
    DrawRectangleLinesEx(rectangle, 1, LINE);
    DrawText(text, static_cast<int>(rectangle.x) + 8,
             static_cast<int>(rectangle.y) + 7, 18,
             active ? RAYWHITE : DARK);
}

float calculateTotal(const std::vector<OrderLine>& order,
                     const std::vector<Item>& items)
{
    float total = 0.0f;

    for (const OrderLine& line : order)
        total += items[line.itemIndex].price * line.quantity;

    return total;
}

int main()
{
    InitWindow(1100, 700, "Bon Appetit - Hotel Menu Manager");
    SetTargetFPS(60);

    std::vector<Item> items = loadItems();
    std::vector<OrderLine> order;

    int page = 0;
    int selectedCategory = 0;
    int ordersPlaced = 0;
    float salesTotal = 0.0f;
    std::string message;

    bool addItemOpen = false;
    bool nameSelected = false;
    bool priceSelected = false;
    char newName[64] = "";
    char newPrice[20] = "";

    Rectangle navigation[] = {
        {12, 95, 196, 42},
        {12, 143, 196, 42},
        {12, 191, 196, 42},
        {12, 239, 196, 42},
        {12, 287, 196, 42}
    };

    Rectangle addButton{910, 100, 155, 42};
    Rectangle placeOrderButton{890, 600, 175, 42};
    Rectangle saveButton{570, 445, 125, 42};
    Rectangle cancelButton{430, 445, 125, 42};

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 mouse = GetMousePosition();

            if (addItemOpen)
            {
                Rectangle nameBox{400, 300, 300, 40};
                Rectangle priceBox{400, 370, 300, 40};

                nameSelected = CheckCollisionPointRec(mouse, nameBox);
                priceSelected = CheckCollisionPointRec(mouse, priceBox);

                if (CheckCollisionPointRec(mouse, cancelButton))
                {
                    addItemOpen = false;
                }
                else if (CheckCollisionPointRec(mouse, saveButton))
                {
                    char* end = nullptr;
                    float price = std::strtof(newPrice, &end);

                    if (newName[0] != '\0' &&
                        end != newPrice &&
                        *end == '\0' &&
                        price > 0.0f)
                    {
                        int categoryIndex =
                            selectedCategory == 0 ? 1 : selectedCategory;

                        items.push_back({
                            newName,
                            categories[categoryIndex],
                            price,
                            true
                        });

                        if (saveItems(items))
                        {
                            addItemOpen = false;
                            message = "Item saved to menu.txt";
                        }
                        else
                        {
                            message = "Could not save menu.txt";
                        }
                    }
                    else
                    {
                        message = "Enter a name and a valid price.";
                    }
                }
            }
            else
            {
                for (int i = 0; i < 5; i++)
                {
                    if (CheckCollisionPointRec(mouse, navigation[i]))
                        page = i;
                }

                if (page == 1 && CheckCollisionPointRec(mouse, addButton))
                {
                    addItemOpen = true;
                    newName[0] = '\0';
                    newPrice[0] = '\0';
                    nameSelected = false;
                    priceSelected = false;
                }

                if (page == 2)
                {
                    for (int i = 0; i < 5; i++)
                    {
                        Rectangle categoryButton{
                            260.0f + i * 150, 170, 135, 48
                        };

                        if (CheckCollisionPointRec(mouse, categoryButton))
                        {
                            selectedCategory = i;
                            page = 1;
                        }
                    }
                }

                if (page == 1)
                {
                    int row = 0;

                    for (int i = 0; i < static_cast<int>(items.size()) &&
                                    row < 8; i++)
                    {
                        const Item& item = items[i];

                        if (!item.available)
                            continue;

                        if (selectedCategory != 0 &&
                            item.category != categories[selectedCategory])
                            continue;

                        Rectangle itemRow{260, 220.0f + row * 52, 800, 48};

                        if (CheckCollisionPointRec(mouse, itemRow))
                        {
                            int lineIndex = 0;

                            while (lineIndex < static_cast<int>(order.size()) &&
                                   order[lineIndex].itemIndex != i)
                            {
                                lineIndex++;
                            }

                            if (lineIndex == static_cast<int>(order.size()))
                                order.push_back({i, 1});
                            else
                                order[lineIndex].quantity++;

                            message = item.name + " added to order";
                        }

                        row++;
                    }
                }

                if (page == 3)
                {
                    int row = 0;
                    bool controlClicked = false;

                    for (int i = 0; i < static_cast<int>(order.size()); i++)
                    {
                        float y = 230 + row * 48;

                        Rectangle minusButton{700, y - 4, 38, 34};
                        Rectangle plusButton{784, y - 4, 38, 34};
                        Rectangle removeButton{980, y - 4, 70, 34};

                        if (CheckCollisionPointRec(mouse, minusButton))
                        {
                            order[i].quantity--;

                            if (order[i].quantity <= 0)
                                order.erase(order.begin() + i);

                            controlClicked = true;
                            break;
                        }

                        if (CheckCollisionPointRec(mouse, plusButton))
                        {
                            order[i].quantity++;
                            controlClicked = true;
                            break;
                        }

                        if (CheckCollisionPointRec(mouse, removeButton))
                        {
                            order.erase(order.begin() + i);
                            controlClicked = true;
                            break;
                        }

                        row++;
                    }

                    if (!controlClicked &&
                        CheckCollisionPointRec(mouse, placeOrderButton) &&
                        !order.empty())
                    {
                        salesTotal += calculateTotal(order, items);
                        ordersPlaced++;
                        order.clear();
                        message = "Order placed successfully.";
                    }
                }
            }
        }

        if (addItemOpen)
        {
            int character = GetCharPressed();

            while (character > 0)
            {
                if (nameSelected && std::strlen(newName) < 60)
                {
                    int length = static_cast<int>(std::strlen(newName));
                    newName[length] = static_cast<char>(character);
                    newName[length + 1] = '\0';
                }

                if (priceSelected &&
                    std::strlen(newPrice) < 16 &&
                    ((character >= '0' && character <= '9') ||
                     character == '.'))
                {
                    int length = static_cast<int>(std::strlen(newPrice));
                    newPrice[length] = static_cast<char>(character);
                    newPrice[length + 1] = '\0';
                }

                character = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                if (nameSelected && std::strlen(newName) > 0)
                    newName[std::strlen(newName) - 1] = '\0';

                if (priceSelected && std::strlen(newPrice) > 0)
                    newPrice[std::strlen(newPrice) - 1] = '\0';
            }
        }

        BeginDrawing();
        ClearBackground(BG);

        DrawRectangle(0, 0, 1100, 70, DARK);
        drawText("HOTEL MENU MANAGER", 30, 22, 25, RAYWHITE);
        drawText("Admin: Laiba", 930, 25, 18, RAYWHITE);

        DrawRectangle(0, 70, 220, 630, Color{232, 224, 210, 255});

        const char* pageNames[] = {
            "Dashboard", "Menu", "Categories", "Orders", "Reports"
        };

        for (int i = 0; i < 5; i++)
            drawButton(navigation[i], pageNames[i], page == i);

        if (page == 0)
        {
            drawText("Welcome to Our Restaurant", 270, 145, 34, DARK);
            drawText("BON APPETIT", 270, 200, 30, APP_GOLD);
            drawText("Menu items: " + std::to_string(items.size()),
                     270, 300, 22, DARK);
            drawText("Orders placed: " + std::to_string(ordersPlaced),
                     270, 345, 22, DARK);

            char salesText[80];
            std::snprintf(salesText, sizeof(salesText),
                          "Sales total: $%.2f", salesTotal);
            drawText(salesText, 270, 390, 22, DARK);
        }

        if (page == 1)
        {
            drawText("Menu Items", 260, 100, 29, DARK);
            drawButton(addButton, "+ Add Item");

            drawText(std::string("Category: ") +
                     categories[selectedCategory] +
                     " | click a dish to add it",
                     260, 158, 17, MUTED);

            DrawRectangle(260, 190, 800, 30, Color{225, 215, 198, 255});
            drawText("DISH", 275, 196, 15, DARK);
            drawText("CATEGORY", 620, 196, 15, DARK);
            drawText("PRICE", 850, 196, 15, DARK);

            int row = 0;

            for (const Item& item : items)
            {
                if (!item.available || row >= 8)
                    continue;

                if (selectedCategory != 0 &&
                    item.category != categories[selectedCategory])
                    continue;

                Rectangle itemRow{260, 220.0f + row * 52, 800, 48};
                DrawRectangleRec(itemRow, PANEL);
                DrawRectangleLinesEx(itemRow, 1, LINE);

                drawText(item.name, 275, itemRow.y + 14, 16, DARK);
                drawText(item.category, 620, itemRow.y + 14, 16, DARK);

                char priceText[40];
                std::snprintf(priceText, sizeof(priceText),
                              "$%.2f", item.price);
                drawText(priceText, 850, itemRow.y + 14, 16, DARK);
                row++;
            }

            drawText(message, 260, 650, 15, SAGE);
        }

        if (page == 2)
        {
            drawText("Choose Category", 260, 110, 30, DARK);

            for (int i = 0; i < 5; i++)
            {
                Rectangle categoryButton{
                    260.0f + i * 150, 170, 135, 48
                };
                drawButton(categoryButton, categories[i],
                           selectedCategory == i);
            }

            int y = 260;

            for (const Item& item : items)
            {
                if (y > 650)
                    break;

                drawText(item.category + " - " + item.name,
                         275, y, 18, DARK);
                y += 34;
            }
        }

        if (page == 3)
        {
            drawText("Current Order", 260, 105, 30, DARK);
            drawText("Dish", 275, 190, 16, MUTED);
            drawText("Qty", 705, 190, 16, MUTED);
            drawText("Amount", 850, 190, 16, MUTED);

            int row = 0;

            for (const OrderLine& line : order)
            {
                int y = 230 + row * 48;
                drawText(items[line.itemIndex].name, 275, y + 4, 17, DARK);

                drawButton({700, static_cast<float>(y - 4), 38, 34}, "-");
                drawText(std::to_string(line.quantity), 750, y + 4, 18, DARK);
                drawButton({784, static_cast<float>(y - 4), 38, 34}, "+");

                char amountText[40];
                std::snprintf(amountText, sizeof(amountText),
                              "$%.2f",
                              items[line.itemIndex].price * line.quantity);
                drawText(amountText, 850, y + 4, 17, DARK);

                drawButton({980, static_cast<float>(y - 4), 70, 34}, "Remove");
                row++;
            }

            char totalText[70];
            std::snprintf(totalText, sizeof(totalText),
                          "TOTAL: $%.2f", calculateTotal(order, items));
            drawText(totalText, 760, 550, 24, DARK);

            drawButton(placeOrderButton, "Place Order", !order.empty());
            drawText(message, 260, 620, 16, SAGE);
        }

        if (page == 4)
        {
            drawText("Reports", 260, 110, 30, DARK);
            drawText("Orders placed: " + std::to_string(ordersPlaced),
                     260, 170, 20, DARK);

            char salesText[80];
            std::snprintf(salesText, sizeof(salesText),
                          "Recorded sales: $%.2f", salesTotal);
            drawText(salesText, 260, 210, 20, DARK);
        }

        if (addItemOpen)
        {
            DrawRectangle(0, 0, 1100, 700, Color{0, 0, 0, 125});
            DrawRectangle(350, 220, 400, 300, Color{250, 244, 230, 255});
            DrawRectangleLines(350, 220, 400, 300, APP_GOLD);

            drawText("Add Menu Item", 400, 245, 25, DARK);
            drawText("Name", 400, 280, 16, DARK);

            DrawRectangle(400, 300, 300, 40, PANEL);
            DrawRectangleLines(400, 300, 300, 40,
                               nameSelected ? APP_GOLD : LINE);
            drawText(newName, 410, 310, 18, DARK);

            drawText("Price", 400, 350, 16, DARK);
            DrawRectangle(400, 370, 300, 40, PANEL);
            DrawRectangleLines(400, 370, 300, 40,
                               priceSelected ? APP_GOLD : LINE);
            drawText(newPrice, 410, 380, 18, DARK);

            drawButton(cancelButton, "Cancel");
            drawButton(saveButton, "Save Item", true);
            drawText(message, 400, 490, 15, APP_RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}