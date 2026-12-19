import { Component, signal } from '@angular/core';
import { CommonModule } from '@angular/common';
import { FormsModule } from '@angular/forms';
import { Router } from '@angular/router';
import { AuthenticationService } from '../services/authentication';
import { User } from '../models/user';

@Component({
  selector: 'app-login',
  imports: [CommonModule, FormsModule],
  templateUrl: './login.html',
  styleUrl: './login.css',
})
export class Login {
  formError = signal<string>('');

  credentials = {
    email: '',
    password: ''
  };

  constructor(
    private router: Router,
    private authenticationService: AuthenticationService
  ) {}

  public onLoginSubmit(): void {
    this.formError.set('');

    if (!this.credentials.email || !this.credentials.password) {
      this.formError.set('All fields are required, please try again');
      return;
    }

    const user = { email: this.credentials.email, name: '' } as User;

    this.authenticationService.login(user, this.credentials.password).subscribe({
      next: () => {
        this.router.navigate(['']);
      },
      error: () => {
        this.formError.set('Login failed. Check your email and password.');
      }
    });
  }
}