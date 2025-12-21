
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PATH 256
#define MAX_COMMAND 512

void create_directory();
void display_menu();
void list_files();
void change_permissions();
void create_file();
void delete_file();
void create_symbolic_link();
void copy_file();
void move_file();
void use_redirection();
void set_alias();
void view_file_contents();
void find_file();
void compress_file();
void filter_by_permissions();

char current_user[50];
char user_type[20];

int main()
{
  printf("==Banking System==\n");

  printf("select user type:\n");
  printf("1. Admin\n");
  printf("2. Employee\n");
  printf("3. Customer\n");
  printf("Enter choice (1-3):");

  int user_choice;
  scanf("%d", &user_choice);
  getchar();

  switch (user_choice)
  {
  case 1:
    strcpy(user_type, "Admin");
    strcpy(current_user, "admin_user");
    break;
  case 2:
    strcpy(user_type, "Employee");
    strcpy(current_user, "employee_user");
    break;
  case 3:
    strcpy(user_type, "Customer");
    strcpy(current_user, "customer_user");
    break;
  default:
    strcpy(user_type, "customer");
    strcpy(current_user, "customer_user");
  }

  create_directory();

  int choice;
  do
  {
    display_menu();
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
    case 1:
      list_files();
      break;
    case 2:
      change_permissions();
      break;
    case 3:
      create_file();
      break;
    case 4:
      delete_file();
      break;
    case 5:
      create_symbolic_link();
      break;
    case 6:
      copy_file();
      break;
    case 7:
      move_file();
      break;
    case 8:
      use_redirection();
      break;
    case 9:
      set_alias();
      break;
    case 10:
      view_file_contents();
      break;
    case 11:
      find_file();
      break;
    case 12:
      if (strcmp(user_type, "Admin") == 0)
      {
        compress_file();
      }
      else
      {
        printf("Access denied! Admin only.\n");
      }
      break;
    case 13:
      if (strcmp(user_type, "Admin") == 0)
      {
        filter_by_permissions();
      }
      else
      {
        printf("Access denied! Admin only.\n");
      }
      break;
    case 0:
      printf("Exiting...\n");
      break;
    default:
      printf("Invalid choice. Please try again.\n");
    }

    if (choice != 0)
    {
      printf("press enter to continue...");
      getchar();
    }
  } while (choice != 0);

  return 0;
}

void create_directory()
{
  system("mkdir -p bank/admin");
  system("mkdir -p bank/admin/account_data");
  system("mkdir -p bank/admin/platform_settings");
  system("mkdir -p bank/admin/transactions");
  system("mkdir -p bank/employees");
  system("mkdir -p bank/employees/customer_accounts");
  system("mkdir -p bank/employees/customer_accounts/pending");
  system("mkdir -p bank/employees/transaction_logs");
  system("mkdir -p bank/employees/transaction_logs/completed");
  system("mkdir -p bank/employees/transaction_logs/pending");
  system("mkdir -p bank/customers");
  system("mkdir -p bank/customers/account_details");
  system("mkdir -p bank/customers/transaction_history");
  system("mkdir -p bank/archive");
  system("mkdir -p bank/archive/admin");
  system("mkdir -p bank/archive/admin/account_data");
  system("mkdir -p bank/archive/admin/platform_settings");
  system("mkdir -p bank/archive/admin/transactions");
  printf("Directory structure created/verified.\n");
}

void display_menu()
{
  printf("\n======= Banking System =======\n");
  printf("Current User: %s (%s)\n", current_user, user_type);
  printf("===============================\n");
  printf("1. List Files/directories\n");
  printf("2. Change permissions of file/directories\n");
  printf("3. Make/delete files/directories\n");
  printf("4. Delete files/directories\n");
  printf("5. Create symbolic link files\n");
  printf("6. Copy files/directories\n");
  printf("7. Move files/directories\n");
  printf("8. Use redirection to create or update files\n");
  printf("9. Set and use aliases for common tasks\n");
  printf("10. View file content using cat, head, and tail\n");
  printf("11. Find files or directories using find or grep\n");

  if (strcmp(user_type, "Admin") == 0)
  {
    printf("12. Compress files/directories for archiving\n");
    printf("13. Filter files by permission\n");
  }

  printf("0. Exit\n");
  printf("================================\n");
}

void list_files()
{
  char path[MAX_PATH];

  if (strcmp(user_type, "Admin") == 0)
  {
    printf("\nSelect directory to list:\n");
    printf("1. Admin directory\n");
    printf("2. Employees directory\n");
    printf("3. Customers directory\n");
    printf("4. Archive directory\n");
    printf("5. Custom path\n");
    printf("Choice: ");

    int choice;
    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
    case 1:
      strcpy(path, "bank/admin");
      break;
    case 2:
      strcpy(path, "bank/employees");
      break;
    case 3:
      strcpy(path, "bank/customers");
      break;
    case 4:
      strcpy(path, "bank/archive");
      break;
    case 5:
      printf("Enter path: ");
      fgets(path, MAX_PATH, stdin);
      path[strcspn(path, "\n")] = 0;
      break;
    default:
      strcpy(path, "bank/admin");
    }
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    printf("\nSelect directory to list:\n");
    printf("1. Employee directory\n");
    printf("2. Customers directory (view only)\n");
    printf("3. Custom path\n");
    printf("Choice: ");

    int choice;
    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
    case 1:
      strcpy(path, "bank/employees");
      break;
    case 2:
      strcpy(path, "bank/customers");
      break;
    case 3:
      printf("Enter path: ");
      fgets(path, MAX_PATH, stdin);
      path[strcspn(path, "\n")] = 0;
      break;
    default:
      strcpy(path, "bank/employees");
    }
  }
  else
  {
    printf("\nSelect directory to list:\n");
    printf("1. My account details\n");
    printf("2. My transaction history\n");
    printf("Choice: ");

    int choice;
    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
    case 1:
      strcpy(path, "bank/customers/account_details");
      break;
    case 2:
      strcpy(path, "bank/customers/transaction_history");
      break;
    default:
      strcpy(path, "bank/customers");
    }
  }

  char command[MAX_COMMAND];
  snprintf(command, MAX_COMMAND, "ls -la %s", path);
  printf("\nListing files in %s:\n", path);
  printf("----------------------------------------\n");
  system(command);
  printf("----------------------------------------\n");
}

void change_permissions()
{
  if (strcmp(user_type, "Admin") != 0)
  {
    printf("Permission denied. Only Admin can change permissions.\n");
    return;
  }

  printf("\n====Change Permissions====\n");
  char path[MAX_PATH];
  char permission[5];

  printf("Enter the path of the file/directory: ");
  fgets(path, MAX_PATH, stdin);
  path[strcspn(path, "\n")] = 0;

  printf("Enter new permission (3 digits, e.g., 755): ");
  fgets(permission, 5, stdin);
  permission[strcspn(permission, "\n")] = 0;

  char fullpath[MAX_PATH];
  snprintf(fullpath, MAX_PATH, "bank/%s", path);

  char command[MAX_COMMAND];
  snprintf(command, MAX_COMMAND, "chmod %s %s", permission, fullpath);

  if (system(command) == 0)
  {
    printf("Permissions changed successfully.\n");
  }
  else
  {
    printf("Failed to change permissions.\n");
  }
}

void create_file()
{
  printf("\n=== Create File/Directory ===\n");
  printf("1. Create file\n");
  printf("2. Create directory\n");
  printf("Choice: ");

  int choice;
  scanf("%d", &choice);
  getchar();

  char name[MAX_PATH];
  printf("Enter name: ");
  fgets(name, MAX_PATH, stdin);
  name[strcspn(name, "\n")] = 0;

  char path[MAX_PATH];

  if (strcmp(user_type, "Admin") == 0)
  {
    printf("Create in:\n1. Admin area\n2. Employees area\n3. Customers area\nChoice: ");
    int area;
    scanf("%d", &area);
    getchar();

    if (area == 1)
      snprintf(path, MAX_PATH, "bank/admin/%s", name);
    else if (area == 2)
      snprintf(path, MAX_PATH, "bank/employees/%s", name);
    else
      snprintf(path, MAX_PATH, "bank/customers/%s", name);
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    snprintf(path, MAX_PATH, "bank/employees/%s", name);
  }
  else
  {
    snprintf(path, MAX_PATH, "bank/customers/%s", name);
  }

  if (choice == 1)
  {
    FILE *fp = fopen(path, "w");
    if (fp)
    {
      printf("Enter file content (type END on new line to finish):\n");
      char content[500];
      while (1)
      {
        fgets(content, 500, stdin);
        if (strcmp(content, "END\n") == 0)
          break;
        fputs(content, fp);
      }
      fclose(fp);
      printf("File created: %s\n", path);
    }
    else
    {
      printf("Failed to create file.\n");
    }
  }
  else
  {
    char command[MAX_COMMAND];
    snprintf(command, MAX_COMMAND, "mkdir -p %s", path);
    if (system(command) == 0)
    {
      printf("Directory created: %s\n", path);
    }
    else
    {
      printf("Failed to create directory.\n");
    }
  }
}

void delete_file()
{
  printf("\n=== Delete File/Directory ===\n");
  char path[MAX_PATH];

  printf("Enter file/directory to delete (relative to bank/): ");
  fgets(path, MAX_PATH, stdin);
  path[strcspn(path, "\n")] = 0;

  if (strcmp(user_type, "Customer") == 0)
  {
    if (strstr(path, "admin") != NULL || strstr(path, "employees") != NULL)
    {
      printf("Access Denied! Customers can only delete from customer area.\n");
      return;
    }
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    if (strstr(path, "admin") != NULL)
    {
      printf("Access Denied! Employees cannot delete admin files.\n");
      return;
    }
  }

  printf("Are you sure you want to delete '%s'? (y/n): ", path);
  char confirm;
  scanf("%c", &confirm);
  getchar();

  if (confirm == 'y' || confirm == 'Y')
  {
    char command[MAX_COMMAND];
    snprintf(command, MAX_COMMAND, "rm -rf bank/%s", path);

    if (system(command) == 0)
    {
      printf("Deleted successfully.\n");
    }
    else
    {
      printf("Failed to delete.\n");
    }
  }
  else
  {
    printf("Deletion cancelled.\n");
  }
}

void create_symbolic_link()
{
  if (strcmp(user_type, "Admin") != 0)
  {
    printf("\nAccess Denied! Only Admin can create symbolic links.\n");
    return;
  }

  printf("\n=== Create Symbolic Link ===\n");
  char target[MAX_PATH];
  char linkname[MAX_PATH];

  printf("Enter target file (relative to bank/): ");
  fgets(target, MAX_PATH, stdin);
  target[strcspn(target, "\n")] = 0;

  printf("Enter link name (relative to bank/): ");
  fgets(linkname, MAX_PATH, stdin);
  linkname[strcspn(linkname, "\n")] = 0;

  char command[MAX_COMMAND];
  snprintf(command, MAX_COMMAND, "ln -s bank/%s bank/%s", target, linkname);

  if (system(command) == 0)
  {
    printf("Symbolic link created: bank/%s -> bank/%s\n", linkname, target);
  }
  else
  {
    printf("Failed to create symbolic link.\n");
  }
}
void copy_file()
{
  printf("\n=== Copy File/Directory ===\n");
  char source[MAX_PATH];
  char destination[MAX_PATH];

  printf("Enter source path (relative to bank/): ");
  fgets(source, MAX_PATH, stdin);
  source[strcspn(source, "\n")] = 0;

  printf("Enter destination path (relative to bank/): ");
  fgets(destination, MAX_PATH, stdin);
  destination[strcspn(destination, "\n")] = 0;

  // Access control checks
  if (strcmp(user_type, "Customer") == 0)
  {
    if (strstr(source, "admin") != NULL || strstr(source, "employees") != NULL)
    {
      printf("Access Denied! Customers can only copy from customer area.\n");
      return;
    }
    if (strstr(destination, "admin") != NULL || strstr(destination, "employees") != NULL)
    {
      printf("Access Denied! Customers can only copy to customer area.\n");
      return;
    }
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    if (strstr(source, "admin") != NULL || strstr(destination, "admin") != NULL)
    {
      printf("Access Denied! Employees cannot copy admin files.\n");
      return;
    }
  }

  char command[MAX_COMMAND];
  snprintf(command, MAX_COMMAND, "cp -r bank/%s bank/%s", source, destination);

  if (system(command) == 0)
  {
    printf("Copied successfully: bank/%s -> bank/%s\n", source, destination);
  }
  else
  {
    printf("Failed to copy.\n");
  }
}

void move_file()
{
  printf("\n=== Move File/Directory ===\n");
  char source[MAX_PATH];
  char destination[MAX_PATH];

  printf("Enter source path (relative to bank/): ");
  fgets(source, MAX_PATH, stdin);
  source[strcspn(source, "\n")] = 0;

  printf("Enter destination path (relative to bank/): ");
  fgets(destination, MAX_PATH, stdin);
  destination[strcspn(destination, "\n")] = 0;

  // Access control checks
  if (strcmp(user_type, "Customer") == 0)
  {
    if (strstr(source, "admin") != NULL || strstr(source, "employees") != NULL)
    {
      printf("Access Denied! Customers can only move within customer area.\n");
      return;
    }
    if (strstr(destination, "admin") != NULL || strstr(destination, "employees") != NULL)
    {
      printf("Access Denied! Customers can only move within customer area.\n");
      return;
    }
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    if (strstr(source, "admin") != NULL || strstr(destination, "admin") != NULL)
    {
      printf("Access Denied! Employees cannot move admin files.\n");
      return;
    }
  }

  char command[MAX_COMMAND];
  snprintf(command, MAX_COMMAND, "mv bank/%s bank/%s", source, destination);

  if (system(command) == 0)
  {
    printf("Moved successfully: bank/%s -> bank/%s\n", source, destination);
  }
  else
  {
    printf("Failed to move.\n");
  }
}

void use_redirection()
{
  printf("\n=== Use Redirection ===\n");
  printf("1. Create/Overwrite file (>)\n");
  printf("2. Append to file (>>)\n");
  printf("Choice: ");

  int choice;
  scanf("%d", &choice);
  getchar();

  char filename[MAX_PATH];
  printf("Enter filename (relative to bank/): ");
  fgets(filename, MAX_PATH, stdin);
  filename[strcspn(filename, "\n")] = 0;

  // Check if user can access this file
  if (strcmp(user_type, "Customer") == 0)
  {
    if (strstr(filename, "admin") != NULL || strstr(filename, "employees") != NULL)
    {
      printf("Access Denied! Customers can only modify customer files.\n");
      return;
    }
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    if (strstr(filename, "admin") != NULL)
    {
      printf("Access Denied! Employees cannot modify admin files.\n");
      return;
    }
  }

  printf("Enter content (type END on a new line to finish):\n");

  char tempfile[] = "/tmp/bank_temp.txt";
  FILE *temp = fopen(tempfile, "w");
  if (!temp)
  {
    printf("Error creating temporary file.\n");
    return;
  }

  char line[500];
  while (1)
  {
    fgets(line, 500, stdin);
    if (strcmp(line, "END\n") == 0)
      break;
    fputs(line, temp);
  }
  fclose(temp);

  char command[MAX_COMMAND];
  if (choice == 1)
  {
    snprintf(command, MAX_COMMAND, "cat %s > bank/%s", tempfile, filename);
  }
  else
  {
    snprintf(command, MAX_COMMAND, "cat %s >> bank/%s", tempfile, filename);
  }

  if (system(command) == 0)
  {
    printf("File updated successfully.\n");
  }
  else
  {
    printf("Failed to update file.\n");
  }

  remove(tempfile);
}

void set_alias()
{
  printf("\n=== Set Alias ===\n");
  printf("Note: These aliases are suggestions. To use them, add to ~/.bashrc\n\n");

  printf("Recommended aliases for %s:\n", user_type);
  printf("-----------------------------------\n");

  if (strcmp(user_type, "Admin") == 0)
  {
    printf("alias banklist='ls -la bank/'\n");
    printf("alias viewsettings='cat bank/admin/platform_settings/settings.txt'\n");
    printf("alias checkbackup='ls -la bank/archive/'\n");
    printf("alias backup='tar -czf bank_backup_$(date +%%Y%%m%%d).tar.gz bank/'\n");
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    printf("alias viewtrans='cat bank/employees/transaction_logs/completed/* 2>/dev/null | head -20'\n");
    printf("alias listpending='ls -la bank/employees/customer_accounts/pending/'\n");
    printf("alias viewcustomers='ls -la bank/customers/'\n");
  }
  else
  {
    printf("alias mybalance='cat bank/customers/account_details/*balance.txt 2>/dev/null'\n");
    printf("alias myhistory='cat bank/customers/transaction_history/*history.txt 2>/dev/null'\n");
    printf("alias myfeedback='cat bank/customers/transaction_history/*feedback.txt 2>/dev/null'\n");
  }

  printf("\nCopy and paste these into your terminal to use them temporarily,\n");
  printf("or add them to ~/.bashrc for permanent use.\n");
}

void view_file_contents()
{
  printf("\n=== View File Content ===\n");
  printf("1. View entire file (cat)\n");
  printf("2. View first 10 lines (head)\n");
  printf("3. View last 10 lines (tail)\n");
  printf("Choice: ");

  int choice;
  scanf("%d", &choice);
  getchar();

  char filename[MAX_PATH];
  printf("Enter filename (relative to bank/): ");
  fgets(filename, MAX_PATH, stdin);
  filename[strcspn(filename, "\n")] = 0;

  // Check access
  if (strcmp(user_type, "Customer") == 0)
  {
    if (strstr(filename, "admin") != NULL || strstr(filename, "employees") != NULL)
    {
      printf("Access Denied! Customers can only view customer files.\n");
      return;
    }
  }
  else if (strcmp(user_type, "Employee") == 0)
  {
    if (strstr(filename, "admin") != NULL)
    {
      printf("Access Denied! Employees cannot view admin files.\n");
      return;
    }
  }

  char command[MAX_COMMAND];
  switch (choice)
  {
  case 1:
    snprintf(command, MAX_COMMAND, "cat bank/%s", filename);
    break;
  case 2:
    snprintf(command, MAX_COMMAND, "head -10 bank/%s", filename);
    break;
  case 3:
    snprintf(command, MAX_COMMAND, "tail -10 bank/%s", filename);
    break;
  default:
    printf("Invalid choice.\n");
    return;
  }

  printf("\nFile content:\n");
  printf("----------------------------------------\n");
  system(command);
  printf("----------------------------------------\n");
}

void find_file()
{
  printf("\n=== Find Files/Directories ===\n");
  printf("1. Find by name (find)\n");
  printf("2. Find by content (grep)\n");
  printf("Choice: ");

  int choice;
  scanf("%d", &choice);
  getchar();

  char search_term[MAX_PATH];
  printf("Enter search term: ");
  fgets(search_term, MAX_PATH, stdin);
  search_term[strcspn(search_term, "\n")] = 0;

  char command[MAX_COMMAND];
  if (choice == 1)
  {
    // Limit search based on user type
    if (strcmp(user_type, "Customer") == 0)
    {
      snprintf(command, MAX_COMMAND, "find bank/customers -name '*%s*' 2>/dev/null", search_term);
    }
    else if (strcmp(user_type, "Employee") == 0)
    {
      snprintf(command, MAX_COMMAND, "find bank/employees bank/customers -name '*%s*' 2>/dev/null", search_term);
    }
    else
    {
      snprintf(command, MAX_COMMAND, "find bank/ -name '*%s*' 2>/dev/null", search_term);
    }
  }
  else
  {
    // Limit grep search based on user type
    if (strcmp(user_type, "Customer") == 0)
    {
      snprintf(command, MAX_COMMAND, "grep -r \"%s\" bank/customers/ 2>/dev/null", search_term);
    }
    else if (strcmp(user_type, "Employee") == 0)
    {
      snprintf(command, MAX_COMMAND, "grep -r \"%s\" bank/employees/ bank/customers/ 2>/dev/null", search_term);
    }
    else
    {
      snprintf(command, MAX_COMMAND, "grep -r \"%s\" bank/ 2>/dev/null", search_term);
    }
  }

  printf("\nSearch results:\n");
  printf("----------------------------------------\n");
  system(command);
  printf("----------------------------------------\n");
}

void compress_file()
{
  if (strcmp(user_type, "Admin") != 0)
  {
    printf("Access denied! Only admin can compress files.\n");
    return;
  }

  printf("\n=== Compress Files/Directories for Archiving ===\n");
  char source[MAX_PATH];
  char archive_name[MAX_PATH];

  printf("Enter source to compress (relative to bank/): ");
  fgets(source, MAX_PATH, stdin);
  source[strcspn(source, "\n")] = 0;

  printf("Enter archive name (without .tar.gz): ");
  fgets(archive_name, MAX_PATH, stdin);
  archive_name[strcspn(archive_name, "\n")] = 0;

  char command[MAX_COMMAND];
  snprintf(command, MAX_COMMAND, "tar -czf %s.tar.gz bank/%s", archive_name, source);

  printf("Compressing...\n");
  if (system(command) == 0)
  {
    printf("Successfully created archive: %s.tar.gz\n", archive_name);
    printf("Archive size: ");
    snprintf(command, MAX_COMMAND, "du -h %s.tar.gz", archive_name);
    system(command);
  }
  else
  {
    printf("Failed to create archive.\n");
  }
}

void filter_by_permissions()
{
  if (strcmp(user_type, "Admin") != 0)
  {
    printf("Access denied! Only admin can filter by permissions.\n");
    return;
  }

  printf("\n=== Filter Files by Permissions ===\n");
  printf("1. Find files writable by employees\n");
  printf("2. Find files readable by everyone\n");
  printf("3. Find files executable by anyone\n");
  printf("4. Find files with specific permission\n");
  printf("Choice: ");

  int choice;
  scanf("%d", &choice);
  getchar();

  char command[MAX_COMMAND];
  char directory[MAX_PATH];

  printf("Enter directory to search (relative to bank/): ");
  fgets(directory, MAX_PATH, stdin);
  directory[strcspn(directory, "\n")] = 0;

  printf("\nFiles matching criteria in bank/%s:\n", directory);
  printf("----------------------------------------\n");

  switch (choice)
  {
  case 1:
    // Files writable by group (employees)
    snprintf(command, MAX_COMMAND, "find bank/%s -type f -perm -020 -ls 2>/dev/null", directory);
    break;
  case 2:
    // Files readable by everyone
    snprintf(command, MAX_COMMAND, "find bank/%s -type f -perm -004 -ls 2>/dev/null", directory);
    break;
  case 3:
    // Files executable by anyone
    snprintf(command, MAX_COMMAND, "find bank/%s -type f -perm -001 -ls 2>/dev/null", directory);
    break;
  case 4:
    printf("Enter permission (e.g., 755, 644): ");
    char perm[5];
    fgets(perm, 5, stdin);
    perm[strcspn(perm, "\n")] = 0;
    snprintf(command, MAX_COMMAND, "find bank/%s -type f -perm %s -ls 2>/dev/null", directory, perm);
    break;
  default:
    printf("Invalid choice.\n");
    return;
  }

  system(command);
  printf("----------------------------------------\n");
}